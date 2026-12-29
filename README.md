# 🤖 Ares — Xbotix 2025 Autonomous Robot 🏆

> A fully autonomous competition robot built on an **STM32H743 (Cortex-M7)** that completes a five-task "Galactic Core" mission: line-following with ramps and dead-ends, colour-coded cube pick-and-place, reading state from illuminated "qubit" towers, wall-following ball collection, on-board matrix computation that decides where to **throw** each ball, and a final charged-cell identify-and-place. Built by **Team ZEVEN (University of Moratuwa)**, which **won the University Category** at **Xbotix 2025**, hosted by the Faculty of Engineering, University of Ruhuna.

![Result](https://img.shields.io/badge/🏆_University_Category-Champions-gold) ![Role](https://img.shields.io/badge/Role-Firmware_%7C_Sensor_%26_Robot_Design_%7C_Hand--Soldered-8A2BE2)

![Team](https://img.shields.io/badge/Team-ZEVEN-orange) ![University](https://img.shields.io/badge/University_of-Moratuwa-8A1538) ![Competition](https://img.shields.io/badge/Xbotix_2025-University_Category-brightgreen) ![Host](https://img.shields.io/badge/Host-University_of_Ruhuna-002147)

![STM32H7](https://img.shields.io/badge/STM32H743VIT-Cortex--M7-blue) ![C/C++](https://img.shields.io/badge/C_%2F_C%2B%2B-STM32_HAL-blue) ![VL53L0X](https://img.shields.io/badge/VL53L0X_ToF_×3-blue) ![MPU6050](https://img.shields.io/badge/MPU6050_IMU-blue) ![PID](https://img.shields.io/badge/Dual_PID_Line_%2B_Wall-blue) ![Encoders](https://img.shields.io/badge/Quadrature_Encoder_Odometry-blue) ![OLED](https://img.shields.io/badge/SSD1306_Tuning_UI-blue)

![Ares — side profile](images/robot_side_profile.jpg)

---

## Overview

**Ares** is an autonomous ground robot that must run an entire multi-stage course with **no remote control** — every decision comes from its own sensing, memory and computation. The mission is themed around restoring a fictional "Galactic Core," but underneath the story it is a demanding test of **navigation, perception, on-board computation and precise manipulation**.

My contribution for Team ZEVEN: I **designed the robot and its sensor suite, wrote the firmware, and hand-soldered the electronics**.

Rather than patch the previous year's bot, the team designed a **completely new mechanical system from the ground up** — the result held up under competition pressure: Team ZEVEN was the **only team to complete the mission**, winning by a margin of **800+ points out of 1,000**.

🎥 **[Competition footage](https://youtu.be/Dp0DFYmNDyA)**

## The five tasks

The arena (6.0 m × 3.5 m) chains five tasks that the robot must complete in sequence:

1. **The Stabilizer Trials** — follow an unknown line path (curves, dead-ends, ramps), pick up a **red** and a **blue** cube, and place each into its matching colour socket in a circular chamber.
2. **Quantum Towers Protocol** — read three "qubit" towers (red = 0, green = 1). Two are already lit; the third is dark (superposed), so the robot must **press a button** to collapse it, then read the result — forming a **3-bit value** held in memory.
3. **Firewall of Harmony** — **wall-follow** a corridor and collect five spheres from towers, identifying each as green or red and **counting the greens** as a second binary code.
4. **Firewall Storage Protocol** — combine the Task-2 and Task-3 codes, compute a value, and derive a **quotient and remainder**; then **throw** green balls into the box indexed by the quotient and red balls into the box indexed by the remainder (boxes A–D).
5. **The Last Energy Cell** — find the single *charged* blue cell among decoys, signal the detection, and place it into the slot with the **correct polarity**.

<p align="center">
  <img src="images/shooter_demo.gif" alt="Flywheel shooter placing balls into the target box" width="300"><br>
  <em>Task 4 in testing — the flywheel shooter lands each ball in the target box.</em>
</p>

## How Ares works

### Sensing
- **3× VL53L0X time-of-flight** sensors (left / right / front) on a shared I²C bus — re-addressed at boot — drive wall-following and ranging.
- **Line-sensor array** with junction-type detection for the line-guided tasks.
- **MPU6050 IMU** — gyro integrated into a drift-compensated heading, used for turns and ramp handling.
- **Custom-built colour sensors** — off-the-shelf parts couldn't read reliably at the distances the tasks demanded, so the team built their own using **LDRs paired with addressable LEDs**, giving dependable long-range colour reads even under the arena's tricky competition lighting.
- **Quadrature encoders** (STM32 hardware encoder timers) for closed-loop odometry.

<p align="center">
  <img src="images/custom_color_sensors.jpg" alt="Robot powered on with custom LDR + addressable-LED colour sensors lit" width="360"><br>
  <em>The custom colour sensors lit up — LDRs read under addressable-LED illumination.</em>
</p>

### Control
- **Two independent PID controllers** — one for **line following**, one for **wall following** (with an added heading term) — and **encoder-counted turns** calibrated for 45° / 60° / 90° / 120° / 180°.
- All gains are **live-tunable on the robot** through an on-board **SSD1306 OLED** menu (tuning pages, servo test, colour test, task selection) — no re-flashing between test runs.

<p align="center">
  <img src="images/control_panel.jpg" alt="Top view — OLED, control buttons and rocker switches" width="300"><br>
  <em>On-board control panel: OLED tuning menu, mode buttons and power switches.</em>
</p>

### Actuation
- Dual DC drive motors under PWM with encoder feedback.
- A **4-bar linkage arm** for precise, custom position control, paired with a **custom-designed gripper** engineered for the extra grip strength the pick-and-place tasks demanded.
- A **single-wheel flywheel shooter** for the ball-throwing task (Task 4) — tuned for consistent, repeatable shots — fed by a servo ball-feeder.
- Supporting servos for the **box-lock and charged-cell holder**.

<p align="center">
  <img src="images/arm_gripper.jpg" alt="4-bar linkage arm and custom gripper" width="440"><br>
  <em>The 4-bar linkage arm and custom gripper.</em>
</p>

### On-board computation
The robot doesn't just move — it **computes with what it perceives**. It stores the Task-2 register and the Task-3 ball order/green-count, derives the quotient (`cnt / 4`) and remainder (`cnt % 4`), and uses them to choose the target box for each ball before throwing — the full **perceive → remember → compute → act** loop runs entirely on the MCU.

## Engineering highlights

- **High-performance MCU choice.** The team swapped the usual hobby microcontrollers for an **STM32H743VIT6 (Cortex-M7)** — its **480 MHz** clock and **double-precision FPU** gave the headroom to run three continuous-ranging ToF sensors, the IMU, encoders, custom colour sensing, multiple PWM servo channels and the OLED UI together, with high-frequency control loops to spare.
- **Tune-on-the-robot workflow.** Exposing PID gains and mechanism tests through the OLED menu made competition-day calibration fast and flash-free.
- **Mechanisms as first-class code.** Gripper, arm, feeder, cell-holder and the ESC thrower are each modelled in firmware ([`Core/Src/servo.cpp`](Core/Src/servo.cpp)), so the manipulation sequences are repeatable and testable.
- **Hand-built electronics.** The control board was wired point-to-point and hand-soldered on protoboard.

<p align="center">
  <img src="images/hand_soldered_board.jpg" alt="Hand-soldered point-to-point control board" width="300"><br>
  <em>The hand-soldered, point-to-point wired control board.</em>
</p>

## 🏆 Recognition

- 🥇 **Champions — Xbotix 2025, University Category**, hosted by the Faculty of Engineering, University of Ruhuna.
- **The only team to complete the full mission**, winning by a margin of **800+ points out of 1,000**.

<p align="center">
  <img src="images/champions_team.jpg" alt="Team ZEVEN — Xbotix 2025 University Category Champions" width="440"><br>
  <em>Team ZEVEN — Xbotix 2025 University Category Champions.</em>
</p>

## What I learned

- **Rebuild beats patch when the requirements change.** Designing a completely new mechanical system from the ground up — rather than reusing the previous bot — is what let the robot hold up under competition pressure.
- **Build the sensor when the shelf can't deliver.** Off-the-shelf colour sensors couldn't read reliably at the distances the tasks needed, so rolling our own (LDRs + addressable LEDs) was the difference between guessing and knowing.
- **Buy headroom early.** Choosing the STM32H743 up front meant the control loops, sensing and UI never fought for cycles as the task list grew.

## 📂 Repository contents

- [`Core/`](Core) — the robot firmware: `main.cpp`, per-task logic (`task1`–`task5`), motor/servo/sensor/gyro/OLED drivers
- [`Drivers/`](Drivers) — STM32H7 HAL, CMSIS and the VL53L0X ToF driver
- [`Xbotix_2025.ioc`](Xbotix_2025.ioc) — STM32CubeMX project configuration (pinout, clocks, peripherals)
- `*.ld` — linker scripts for the STM32H743VIT
- `Xbotix 2025 - University Category Version 02.pdf` — the official competition rulebook (mission and task specifications)

> Built with STM32CubeIDE. Open the project folder in CubeIDE, or build the `Debug` target with `make`.

---

### Team ZEVEN
Mindiya Karunasinghe · Thisulaka Gunaweera · Chirath Nirodha · Isath Manvidu
