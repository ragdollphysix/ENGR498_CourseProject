# Parts List: K-LC5 Respiration Monitor

Already on hand: NUCLEO-L476RG, K-LC5-RFB-00C. The AD797s are not usable.

> **Simplified plan (Dec 9):** the radar is first wired straight to the Nucleo. All you need for that is 2× 1 kΩ, 1× 10 µF and 1× 100 nF (the ferrite bead is optional). The op-amp parts in sections A and C are only needed if breathing isn't visible without an amplifier. In that case one MCP6004 and 2× 4.7 µF are enough (see PROJECT_PLAN.md section 3.2).

Everything is chosen to be **through-hole and breadboard-friendly** unless noted. Stock changes daily, so each line lists alternates that can be swapped in without changing the circuit.

---

## A. Op-amps: 5 sections needed (2 stages × I/Q + 1 reference buffer)

Requirements: 3.3 V single supply, rail-to-rail output, CMOS input. Any row below works. **Buy a quad plus a dual (6 sections, 1 spare), or 3 duals.** Buy one extra chip in case one gets damaged.

| Option | Buy | Package | Notes |
|---|---|---|---|
| **MCP6004-I/P + MCP6002-I/P** (Microchip) | 1 + 1 (or 2× MCP6004-I/P) | DIP-14 / DIP-8 | **Top pick.** About $0.50–0.70 each, very widely stocked |
| MCP6024-I/P + MCP6022-I/P (Microchip) | 1 + 1 | DIP-14 / DIP-8 | Lower offset (≤ 0.5 mV), about $1.50–2 each |
| MCP6294-E/P + MCP6292-E/P (Microchip) | 1 + 1 | DIP-14 / DIP-8 | Fine; more bandwidth than needed |
| TLV2374IN + TLV2372IP (TI) | 1 + 1 | DIP-14 / DIP-8 | 2.7–16 V supply |
| LMC6484AIN + LMC6482AIN (TI) | 1 + 1 | DIP-14 / DIP-8 | Classic part; check the SFSU stockroom |
| OPA4344PA + OPA2344PA (TI) | 1 + 1 | DIP-14 / DIP-8 | |
| 3× any dual from the rows above | 3 | DIP-8 | Use this if only the duals are in stock |
| OPA2333, AD8606, TLV9062 (surface-mount) | 3 + 3× SOIC-8-to-DIP adapter boards | SOIC-8 | Only if no DIP parts are available; needs fine soldering |

---

## B. Radar connection and power

| Part | Qty | Spec | Alternates |
|---|---|---|---|
| Resistor 1 kΩ | 2 | 1/4 W | IF load on pins 1 and 3 |
| Ferrite bead | 1 | Through-hole, ≥ 100 mA | Fair-Rite 2743019447, Murata BL01RN1A1D2B, or any through-hole bead. **Fallback:** a 1 Ω resistor in series (75 mV drop) with a 100 µF cap after it |
| Capacitor 10 µF | 1 | Ceramic or electrolytic, ≥ 10 V | At the K-LC5 VCC pin |
| Capacitor 100 nF | 1 | Ceramic | At the K-LC5 VCC pin |
| 5-pin connection | 1 | 2.54 mm pitch | 1×5 female header, or 5 female-to-male jumper wires |

---

## C. I/Q amplifier (both channels plus the reference)

| Part | Qty | Where it goes | Alternates |
|---|---|---|---|
| **Capacitor 4.7 µF, non-polarized** | 4 | AC coupling (2 per channel) | X7R ceramic radial ≥ 10 V, or film. Also OK: 10 µF X7R with 470 kΩ bias resistors. **Avoid electrolytics here:** their leakage current through 1 MΩ creates offset |
| Resistor 1 MΩ | 4 | Bias resistors to 1.65 V | 470 kΩ if using 10 µF coupling caps |
| Resistor 100 kΩ | 4 | Stage-1 Rf ×2, reference divider ×2 | |
| Resistor 1 kΩ | 2 | Stage-1 Rg (gain ≈ 100) | |
| Capacitor 100 nF | 2 | Stage-1 Cf (16 Hz low-pass) | Ceramic |
| Resistor 10 kΩ | 2 | Stage-2 Rg | |
| Resistor 22 kΩ | 2 | Stage-2 fixed part of Rf | 20 kΩ |
| **Trimpot 200 kΩ** | 2 | Stage-2 gain adjustment (gain ≈ 3–23) | Bourns 3362P-1-204LF (single-turn), Bourns 3296W-1-204LF (multi-turn), or any 200 kΩ trimmer. 250 kΩ is also fine |
| Capacitor 47 nF | 2 | Stage-2 Cf | Ceramic; 33–68 nF is fine |
| Resistor 100 Ω | 2 | Series resistor into the ADC pin | |
| Capacitor 100 nF | 4 | ADC pin ×2, op-amp supply decoupling ×2 | Ceramic |
| Capacitor 10 µF | 2 | Reference divider bypass, analog 3.3 V rail | Ceramic or electrolytic |

---

## D. Alarm and user input

| Part | Qty | Spec | Alternates |
|---|---|---|---|
| Buzzer **CUI CEM-1203(42)** | 1 | Magnetic transducer, needs an external drive signal | Any **"transducer" / external-drive** magnetic or piezo sounder, roughly 2–4 kHz. **Don't** get an "indicator"/self-drive buzzer with a built-in oscillator: the DAC must make the tone |
| NPN transistor | 1 | Buzzer driver (emitter follower) | 2N3904, PN2222A, 2N2222, BC547 |
| Diode | 1 | Flyback across the buzzer coil | 1N4148, 1N4001–1N4007 |
| Resistor 1 kΩ | 1 | Transistor base | |
| LED (5 mm) + 330 Ω resistor | 1 each | Optional external alert LED | The on-board LD2 also works |
| Tactile push button (6×6 mm) | 1 | Optional external acknowledge button | The on-board B1 also works; the internal pull-up is enough |

---

## E. Prototyping

| Part | Qty | Notes |
|---|---|---|
| Solderless breadboard (830 tie points) | 1–2 | |
| Jumper wires, male-male and male-female | 1 pack each | The Nucleo Arduino headers are female and the Morpho pins are male |
| USB **Mini-B** cable | 1 | The Nucleo-L476RG uses Mini-B, not Micro-B |

---

## Consolidated passive count

| Value | Total qty |
|---|---|
| 100 Ω | 2 |
| 1 kΩ | 5 |
| 10 kΩ | 2 |
| 22 kΩ | 2 |
| 100 kΩ | 4 |
| 1 MΩ | 4 |
| 330 Ω | 1 (optional) |
| 47 nF ceramic | 2 |
| 100 nF ceramic | 7 |
| 4.7 µF ceramic/film (non-polarized) | 4 |
| 10 µF | 3 |
| 200 kΩ trimpot | 2 |

---

## Getting parts fast

1. **SFSU engineering stockroom first:** resistors, ceramic caps, 2N3904, 1N4148, LEDs, buttons, breadboards, and possibly LMC6482 or MCP6002.
2. **Amazon (often next-day):** a 1/4 W resistor assortment kit, a ceramic capacitor kit that includes 47 nF, 100 nF, 4.7 µF and 10 µF, a 3296 trimpot kit, jumper wires and breadboards. MCP6002 and LMC6482 DIP packs are also sold there. Counterfeits happen, so buy a few extra.
3. **DigiKey / Mouser / Newark / Arrow:** for the op-amps and the buzzer. Pick whichever option in section A shows in stock, put everything specific in **one** order, and choose 2-day or overnight shipping.
