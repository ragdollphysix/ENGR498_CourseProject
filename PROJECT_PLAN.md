# Respiration Monitor with Apnea Alert: Simple Plan

**Team "Elijah's II"**, ENGR 498 Fall 2026, presentation **Friday Dec 11**
**Hardware:** NUCLEO-L476RG + RFbeam K-LC5-RFB-00C (24 GHz radar, 3.3 V version)
**Software:** STM32CubeMX + STM32CubeIDE + FreeRTOS

**Guiding rule: everything as simple as possible.** No DMA for the ADC, no timer-triggered sampling, no extra libraries, three tasks, single-key commands.

---

## 1. How it works (one paragraph)

The radar points at the person's chest. When the chest moves, the radar's two outputs (I and Q) change. Twenty times a second the STM32 reads both outputs with the ADC. It turns I and Q into an **angle**, which follows the chest moving in and out. Every 10 seconds it counts the breaths in the last 30 seconds and prints the breathing rate. If the chest stops moving for 10 seconds (apnea), the buzzer sounds (driven by the DAC) and the LED turns on until someone presses the blue button. Everything is shown and controlled on a serial terminal on the laptop.

## 2. Course requirements, and how each one is met

| Requirement | How |
|---|---|
| ADC | Reads radar I (PA0) and Q (PA1) |
| DAC | Makes the buzzer tone (PA4) |
| USART | Serial terminal over the USB cable (USART2) |
| GPIO | Blue button B1 (interrupt) to acknowledge, green LED LD2 for the alarm |
| RTOS | FreeRTOS with 3 tasks |

---

## 3. Hardware

### 3.1 Radar: start WITHOUT an amplifier

Wire the radar straight to the Nucleo first. If breathing is visible on the serial plotter, **you're done and no amplifier is needed.**

| K-LC5 pin | Connect to |
|---|---|
| 1 (Q output) | Nucleo **A1 (PA1)**, plus a **1 kΩ resistor to GND** |
| 2 (VCC) | Nucleo **3V3**, plus **10 µF and 100 nF** capacitors from this pin to GND, placed close to the radar |
| 3 (I output) | Nucleo **A0 (PA0)**, plus a **1 kΩ resistor to GND** |
| 4 (GND) | Nucleo **GND** |
| 5 (VCO) | **Nothing**, leave it unconnected |

- Sit **30–50 cm** in front of the radar, aimed at the chest.
- Don't touch the radar pins with your fingers while it's unplugged; static can damage it.

### 3.2 Amplifier: ONLY if breathing isn't visible without it

One MCP6004 chip. Each channel (I and Q) gets the same circuit:

```
Radar output ──┬── 4.7 µF ──┬────────── op-amp + input
               │            │
             1 kΩ         1 MΩ
               │            │
              GND         1.65 V (from the third op-amp, see below)

op-amp − input ── 1 kΩ ── 1.65 V
op-amp − input ── 100 kΩ ── op-amp output     (gain ≈ 100)
op-amp − input ── 47 nF  ── op-amp output     (removes fast noise)
op-amp output ── Nucleo A0 (I) or A1 (Q)
```

**1.65 V reference:** 3V3 → 100 kΩ → (middle point) → 100 kΩ → GND. Put a 10 µF cap from the middle point to GND, and connect the middle point to the third op-amp wired as a buffer (output tied to its − input). That op-amp's output is the 1.65 V point.

Power the MCP6004 from **3V3 and GND**, with a 100 nF cap across its power pins.

After power-up, wait about 20 seconds for the amplifier to settle.

### 3.3 Buzzer

```
DAC (PA4 / A2) ── 1 kΩ ── 2N3904 base
                          2N3904 collector ── 5V
                          2N3904 emitter ──┬── buzzer (+)
                                           │   buzzer (−) ── GND
                                           └── 1N4148 cathode (stripe); anode ── GND
```

The diode sits across the buzzer, stripe toward the emitter side. A higher DAC level makes the beep louder.

---

## 4. Firmware design

### 4.1 Peripherals

| Peripheral | Setup | Why it's simple |
|---|---|---|
| ADC1 | Two channels (PA0, PA1). The **sensor task asks for a reading** every 50 ms. **Hardware oversampling ×256** averages each reading automatically | No DMA, no interrupts, no timer |
| DAC1 + TIM7 | A 2-value table (loud, 0) played over and over gives a **2 kHz beep**. Start and stop it with one function call each | One array and two calls |
| USART2 | `printf` to send. Each typed key arrives by interrupt into a queue | Commands are single keys, so no text parsing |
| B1 (PC13) | Pressing it fires an interrupt that sets an event flag | |
| LD2 (PA5) | On during an alarm | |

### 4.2 FreeRTOS: 3 tasks

| Task | Priority | What it does |
|---|---|---|
| **sensorTask** | AboveNormal | Every 50 ms: read I and Q and store them. Every 1 s: check for apnea. Every 10 s: compute and print the breathing rate. Tells alarmTask when to alarm |
| **alarmTask** | High | Waits for "start alarm" or "button pressed". Turns the buzzer and LED on or off. Saves each event in a small log |
| **termTask** | Normal | Waits for a key from the laptop and does what it says |

RTOS objects (all created in CubeMX):
- `alarmEvents` (event flags): ALARM_START, ACK
- `uartRxQueue` (queue): keys typed on the laptop
- `printMutex` (mutex): so two tasks never print at the same time

### 4.3 Keys on the serial terminal

| Key | Action |
|---|---|
| `h` | Help (list keys) |
| `s` | Status: current breathing rate, alarm state |
| `a` | Acknowledge alarm (same as the blue button) |
| `t` | Test alarm (fake apnea, for testing and as a demo backup) |
| `l` | Show the event log |
| `p` | Plot mode on/off: streams numbers for a serial plotter (see 4.5) |
| `+` / `-` | Raise or lower the low-breathing-rate alarm threshold (starts at 10/min) |

### 4.4 Breathing math (plain C, no libraries)

Keep the last 30 s of readings (600 samples of I and Q).

1. **Center:** subtract the average of I from each I, and the same for Q.
2. **Angle:** `angle = atan2(Q, I)`, then "unwrap" it: if it jumps by more than π, add or subtract 2π. The angle follows the chest.
3. **Clean up:** a 1 s moving average removes jitter. Subtracting a 6 s moving average removes slow drift. What's left is the **breathing wave**.
4. **Rate:** count how many times the breathing wave crosses zero going upward in 30 s, then multiply by 2 to get breaths per minute.
5. **Apnea:** if the breathing wave's size (max − min) in the last 10 s is less than ¼ of its usual size, that's apnea, so start the alarm.

**Backup if the angle looks messy:** skip steps 1–2 and use the I channel directly (a one-line change).

### 4.5 Seeing the signal live

Press `p` and open a serial plotter, for example the **Arduino IDE's Serial Plotter** (Tools → Serial Plotter, 115200 baud). It draws the breathing wave live. This is the easiest way to debug, and it looks great in the demo.

---

## 5. CubeMX setup (order matters)

1. **SYS:** Debug **Serial Wire**, Timebase **TIM17**.
2. **GPIO → PC13:** **External Interrupt Mode with Falling edge**, **No pull**.
3. **TIM7:** ✔ Activated, Prescaler **0**, Counter Period **19999**, Trigger Event **Update Event**. That's 4 kHz, which plays the 2-value table as a 2 kHz beep.
4. **ADC1:**
   - IN5 **Single-ended**, IN6 **Single-ended**. **No DMA.**
   - Continuous **Disabled**, DMA Continuous Requests **Disabled**, End Of Conversion **End of single conversion**, Overrun **data overwritten**
   - Number Of Conversion **2** (Scan **Enabled**)
   - External Trigger **Regular Conversion launched by software**
   - Oversampling **Enable**, Ratio **256**, Right Shift **4 bits**, Triggered Oversampling **Disabled**. Each reading is a number from 0 to 65535, where 65535 = 3.3 V.
   - Rank 1 = **Channel 5**, Rank 2 = **Channel 6**, both **247.5 Cycles**
5. **DAC1:** OUT1 **Connected to external pin only**. DMA Settings → Add **DAC_CH1**, **Circular**, **Half Word**. Then: Output Buffer **Enable**, Trigger **Timer 7 Trigger Out event**.
6. **USART2:** leave 115200 8N1. NVIC Settings: ✔ **USART2 global interrupt**. **No DMA.**
7. **Clock Configuration:** HCLK **80**, press Enter. ADC Clock Mux **SYSCLK**.
8. **FREERTOS:** Interface **CMSIS_V2**.
   - Config: TOTAL_HEAP_SIZE **32768**, CHECK_FOR_STACK_OVERFLOW **Option2**.
   - Advanced: USE_NEWLIB_REENTRANT **Enabled**.
   - Tasks (all **1024** words stack, code generation **Default**):

     | Task | Priority | Entry function |
     |---|---|---|
     | sensorTask | osPriorityAboveNormal | StartSensorTask |
     | alarmTask | osPriorityHigh | StartAlarmTask |
     | termTask | osPriorityNormal | StartTermTask |

   - Queue: `uartRxQueue`, size **64**, item **uint8_t**
   - Mutex: `printMutex`
   - Events: `alarmEvents`
9. **NVIC:** ✔ **EXTI line[15:10]** enabled. ✔ **Uses FreeRTOS functions** on EXTI line[15:10] and USART2 global interrupt.
10. **Project Manager:** name `RespMonitor`, location **without spaces** (for example `C:\SFSU\RespMonitor`), toolchain **STM32CubeIDE**.
11. **GENERATE CODE** → open in CubeIDE → **Build**. Then turn on float printing: Project → Properties → C/C++ Build → Settings → MCU Settings → ✔ **Use float with printf from newlib-nano**.

---

## 6. Step-by-step checklist

The CubeMX project (`ENGR498Final`) is generated and checked. ✅

**A. Code (no board needed).** Each step must build with 0 errors before moving on.
1. **Printing:** make `printf` go out over the USB cable, protected by `printMutex`. Print a startup message.
2. **Keys:** each typed key goes into `uartRxQueue` by interrupt. termTask reads keys and handles `h s a t l p + -` (ignoring Enter).
3. **Button:** pressing B1 sends ACK to `alarmEvents`.
4. **Buzzer:** functions `Buzzer_On()` / `Buzzer_Off()` using the 2-value DAC table + TIM7.
5. **Alarm task:** waits for ALARM_START or ACK, turns the buzzer and LED on or off, and saves each event in the log.
6. **Sensor task, part 1:** read I and Q every 50 ms, keep the last 30 s, and print `I,Q` in plot mode.
7. **Sensor task, part 2:** breathing math (center → angle → unwrap → smooth → count breaths → apnea check), plus a rate report every 10 s.
8. **Safety:** stack-overflow hook stops everything and turns the LED on.

**B. Wiring (board unpowered).**
9. Buzzer circuit (section 3.3).
10. Radar wired directly to the Nucleo (section 3.1).

**C. Testing (board plugged in).**
11. Flash the code and open the Arduino IDE Serial Monitor (115200). The startup message appears; `h` lists the keys.
12. Press B1 → LED toggles. Press `t` → beep + LED. Press B1 → stops. Press `l` → event shows in the log.
13. Press `p` and open the Serial Plotter. Wave a hand at the radar, then sit 30–50 cm away and breathe.
14. **Decision (Thursday noon at the latest):** is breathing clearly visible? Yes → skip step 15. No → step 15.
15. *(Only if needed)* Build the amplifier (section 3.2) and repeat step 13.
16. Accuracy tests: compare the printed rate with a hand count; hold your breath 15 s and the alarm should go off. Adjust thresholds if needed.
17. Measurements for the slides: MCU current on JP6, buzzer loudness with a phone app at 10 cm.

**D. Presentation.**
18. Slides (outline under "Slides" in 6.1).
19. Rehearse the demo twice with the real hardware.
20. Friday: arrive early, power up, check one reading, present.

## 6.1 Schedule

| Day | Hardware | Firmware | Done when |
|---|---|---|---|
| **Wed 12/9** | Wire the radar directly (3.1). Build the buzzer circuit (3.3) | CubeMX (section 5). Then: `printf` works, the button lights the LED, the buzzer beeps, ADC readings stream in plot mode | **Breathing visible on the serial plotter** (or you know the amplifier is needed) |
| **Thu 12/10** | Amplifier **only if needed** (decide by noon) | Breathing math, alarm, keys, event log. Test: count breaths by hand vs the printed rate; hold breath 15 s → alarm | Full demo works. Slides done. Rehearse twice |
| **Fri 12/11** | Arrive early, power up, check one reading | | Present |

### Demo script (about 3 minutes)
1. A volunteer sits in front of the radar. Press `p` to show the live breathing wave, then `s` to show the rate. Compare it to a hand count.
2. The volunteer holds their breath for about 15 s. The buzzer and LED turn on. Press the blue button and it stops.
3. Press `l` to show the event logged.
4. If the live signal misbehaves, press `t` to show the alarm path anyway.

### Slides
Problem → hardware (radar + wiring/amplifier) → the 3 RTOS tasks → breathing math → test results → live demo → what we'd improve.

---

## 7. Notes for the report

- The sensor changed from the K-LC2 to the **K-LC5**: update reference [8] and the block diagram.
- Fill in the blank "buzzer volume of ___" requirement. Measure it with a phone sound-meter app at 10 cm.
- The proposal's "< 13 breaths/min" warning would go off for healthy, relaxed people (normal is 12–20). The threshold is adjustable with `+`/`-` and starts at 10.
- Power: measure MCU current with an ammeter across jumper **JP6**. The radar's own ~75 mA is separate.

Parts: see [PARTS_LIST.md](PARTS_LIST.md). The amplifier parts are only needed if section 3.2 turns out to be necessary.
