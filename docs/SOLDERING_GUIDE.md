# Soldering Guide

Complete guide for beginners using the Pinecil V2 with lead-free Sn99.3/Cu0.7 solder.

---

## 1. Safety Rules

- **Ventilation**: Solder flux produces fumes. Work near open window or use a small USB fan blowing smoke away from your face. Not toxic in small amounts but irritating over time.
- **Hot iron**: Tip reaches 350°C. Set it down on the stand or a heat-safe surface (ceramic plate works). Never leave unattended while on.
- **Auto-sleep**: Pinecil V2 has accelerometer-based sleep. If you set it down for ~60 seconds, it cools down automatically. Still — don't rely on this exclusively.
- **Burns**: If you touch the tip or a freshly soldered joint, run cold water on the burn immediately. Keep a glass of water nearby.
- **Eyes**: Solder can occasionally spit small droplets. Not common with lead-free, but safety glasses are cheap insurance.
- **Lead-free is safe to touch**: Your Sn99.3/Cu0.7 solder contains no lead. Wash hands after soldering anyway (flux residue).

---

## 2. Workspace Setup

What you need laid out before you start:

```
┌─────────────────────────────────────────────────────┐
│                                                     │
│  [Pinecil]  [Brass sponge]  [Solder wire]  [Flux]  │
│                                                     │
│              [Breadboard / work piece]              │
│                                                     │
│  [Desoldering braid]    [Helping hands if you have] │
│                                                     │
└─────────────────────────────────────────────────────┘
```

- Good lighting. A desk lamp aimed at your work area.
- Stable surface. Not on your lap, not on a wobbly table.
- Something heat-resistant under the work piece: ceramic tile, silicone mat, or even a piece of cardboard in a pinch.

---

## 3. Pinecil V2 — First Use

### Power
1. Plug 65W USB-C PD charger into the Pinecil's USB-C port
2. The OLED display turns on, shows temperature
3. Pinecil starts in standby (room temperature)

### Set Temperature
- Use the **+** and **-** buttons near the tip to adjust
- **For your Sn99.3/Cu0.7 solder: set to 350°C**
  - Melting point is ~227°C, but 350°C gives good heat transfer and flow
  - Too low (under 300°C): solder won't flow, you'll get cold joints
  - Too high (over 400°C): flux burns too fast, tip degrades faster
- Press the front button (near tip) to start heating
- Takes ~6-8 seconds to reach 350°C. Display shows live temperature.

### Tip Care — Tinning
**Do this FIRST before any real soldering, and every time you start a session.**

1. Wait for iron to reach 350°C
2. Touch solder wire to the tip — it should melt immediately
3. Coat the entire tip surface with a thin layer of solder
4. Wipe ONCE on brass sponge to remove excess
5. Tip should look shiny silver. If it looks dark/oxidized, add more solder and wipe again.

**Why**: An oxidized (dark) tip doesn't transfer heat well. A tinned (shiny) tip transfers heat efficiently. Always keep the tip tinned.

**Between joints**: Quickly touch solder to tip, wipe on brass sponge. This refreshes the tinning.

**End of session**: Add a blob of solder to the tip before turning off. This protects the tip while cooling/stored.

---

## 4. Basic Soldering Technique

### The Two Rules
1. **Heat the joint, not the solder.** Touch the iron to the parts you're joining. Then touch solder to the heated parts. The solder flows to where the heat is.
2. **Both parts must be hot.** If you only heat one side, solder sticks to that side only = cold joint.

### Step-by-Step: Soldering a Pin Header to a Breakout Board

This is the exact technique you'll use for the ICS-43434 mic and MAX98357A amp.

```
Step 1: Position                Step 2: Heat
                                
  pin header                      iron tip
  ↓↓↓↓↓↓                        ↘
  ┌──────┐                      ┌──────┐
  │ PCB  │                      │ PCB  │
  └──────┘                      └──────┘
  pins stick                    touch iron to BOTH
  through holes                 pad AND pin for 2 sec

Step 3: Feed solder             Step 4: Remove
                                
     solder wire                   clean joint!
        ↘                        
  ┌──────┐                      ┌──────┐
  │ PCB  │                      │ PCB  │  
  └──────┘                      └──────┘
  touch solder to               cone/volcano shape
  heated joint                  shiny surface
  (not to iron!)                = good joint
```

Detailed:

1. **Insert pin header** into the breakout board holes. The short side of the pins goes through the board, long side sticks out (that's what plugs into the breadboard).

2. **Secure the board** so it doesn't move. Options:
   - Tape board to table, pins pointing up
   - Use blue-tack/putty to hold the board
   - Solder one corner pin first to lock the header in place, then do the rest

3. **Hold iron** like a pen, near the middle of the handle. Comfortable grip, not death grip.

4. **Touch iron tip** to where the pin meets the pad (the copper ring on the PCB). Touch BOTH the pin AND the pad simultaneously. Hold for **2 seconds**.

5. **Feed solder** to the joint (where pin meets pad), NOT to the iron tip. Touch the solder wire to the junction of pin + pad + iron. The solder should melt and flow around the pin into the pad.

6. **Feed solder for about 1-2 seconds**, then pull solder wire away.

7. **Hold iron for 1 more second** to let solder flow fully, then pull iron away.

8. **Total iron contact time: ~3-4 seconds.** Don't hold longer — excess heat can damage the PCB or component.

9. **Inspect the joint**:
   - GOOD: Shiny, smooth, cone/volcano shape around the pin. Solder wets both pin and pad.
   - BAD: Dull, blobby, ball sitting on top. See "Common Mistakes" below.

10. **Move to next pin.** Wipe tip on brass sponge between every 2-3 joints.

---

## 5. Soldering Wire to a Pad

For connecting speaker wires to the MAX98357A output pads (if no screw terminals):

1. **Tin the wire first** (pre-tin):
   - Strip 3-4mm of insulation from the wire end
   - Hold iron to the bare wire
   - Touch solder to wire — it should wick into the strands
   - Result: wire end is coated in solder, stiff and shiny

2. **Tin the pad**:
   - Touch iron to the PCB pad
   - Feed a small amount of solder onto the pad
   - Remove iron. Pad now has a small dome of solder.

3. **Join them**:
   - Hold the tinned wire against the tinned pad
   - Touch iron to both — the solder melts together
   - Remove iron. Wire is now attached to pad.
   - Total time: ~2 seconds

This "tin both sides, then join" technique is much easier than trying to hold wire + solder + iron at once.

---

## 6. Common Mistakes

### Cold Joint
- **Looks**: Dull, grainy, matte surface. Blob sitting on pad without flowing.
- **Cause**: Not enough heat. Moved the joint before solder solidified.
- **Fix**: Reheat with iron, add a tiny bit of fresh solder (the flux in fresh solder helps it reflow). Hold until smooth and shiny.

### Too Much Solder
- **Looks**: Big blob engulfing the pin, possibly bridging to next pin.
- **Cause**: Fed solder too long.
- **Fix**: Touch iron to the blob to remelt, then either:
  - Drag excess to the next pad (if it needs solder anyway)
  - Use desoldering braid: press braid on blob with iron, braid absorbs solder

### Solder Bridge (two pins connected)
- **Looks**: Solder connects two adjacent pins that shouldn't be connected.
- **Cause**: Too much solder, or pins too close.
- **Fix**: Drag iron between the two pins to separate. If that doesn't work, use desoldering braid to remove excess, then re-solder each pin individually.

### Solder Won't Stick
- **Cause**: Surface is oxidized or dirty. Or iron tip is oxidized.
- **Fix**:
  1. Clean the surface with flux pen. Apply flux, then try again.
  2. Re-tin your iron tip (add fresh solder to tip, wipe on brass).
  3. Make sure temperature is 350°C.

### Lifted Pad
- **Looks**: The copper pad peels off the PCB.
- **Cause**: Too much heat for too long, or prying with the iron.
- **Fix**: If the pad is completely gone, you'll need to scrape the trace and solder to the trace instead. For this project, just get a replacement breakout board — they're cheap.

---

## 7. Desoldering with Braid

Your flux kit includes desoldering braid (Entlötlitze). How to use:

1. Place the braid flat on the joint you want to desolder
2. Press iron on TOP of the braid (through the braid, onto the joint)
3. Heat for 2-3 seconds — solder wicks up into the braid by capillary action
4. Remove iron and braid together (don't lift braid while cold — it'll rip the pad)
5. Cut off the used section of braid (it's saturated with solder now)

Use this for:
- Removing solder bridges
- Fixing mistakes
- Removing too much solder from a joint

---

## 8. This Project — What Needs Soldering

### Minimal soldering required for breadboard prototype:

| Task | Difficulty | Time |
|------|-----------|------|
| Pin headers on ICS-43434 breakout | Easy (6 pins) | 5 min |
| Pin headers on MAX98357A breakout | Easy (7 pins) | 5 min |
| Speaker wire to MAX98357A output | Easy (2 wires) | 3 min |

> **ESP32 DevKitC-1**: Comes fully assembled with pin headers. **No soldering needed.**
>
> **CQR0508 Speaker**: Has JST connector. If MAX98357A has matching JST socket, just plug in. If not, see speaker wire section above.
>
> **Buzzer module**: Has pin headers. Plugs directly into breadboard. **No soldering needed.**

### Order of Operations

1. Solder pin headers onto ICS-43434 breakout (6 pins)
2. Solder pin headers onto MAX98357A breakout (7 pins)
3. If needed: solder speaker wires to MAX98357A output pads
4. Everything else is breadboard plug-in connections with dupont wires

---

## 9. Quick Reference Card

```
Temperature:    350°C for Sn99.3/Cu0.7
Heat time:      2-4 seconds per joint
Solder feed:    1-2 seconds per joint
Good joint:     Shiny, cone-shaped, smooth
Bad joint:      Dull, blobby, grainy

Before session: Tin the tip
Between joints: Wipe on brass, re-tin if needed
After session:  Blob of solder on tip, power off

Heat the JOINT, not the solder.
Both parts must be hot.
When in doubt, add flux.
```
