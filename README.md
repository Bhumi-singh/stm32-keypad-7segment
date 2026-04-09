# 🔢 STM32 Keypad Interface with 7-Segment Display

## 📌 Project Overview

This project demonstrates interfacing a **4x3 matrix keypad** with an **STM32F103C6 microcontroller** and displaying the pressed key on a **7-segment display (SSD)**.

The system initializes with a default display **“S”**, and updates dynamically when a key is pressed.

---

## 🎯 Features

* ✅ Real-time keypad input detection
* ✅ 7-Segment display output (0–9)
* ✅ Default startup display (“S”)
* ✅ Software-based row scanning
* ✅ Debouncing for stable input
* ✅ Proteus simulation included

---

## 🧠 Working Principle

### 🔹 Keypad Scanning

* Rows (PB4–PB7) are driven as **outputs**
* Columns (PB0–PB2) are read as **inputs with pull-up**
* Rows are scanned sequentially (active LOW)
* When a key is pressed → corresponding column goes LOW

### 🔹 Important Fix

Due to **hardware row inversion**, scanning order was reversed:

```c
R4 → R3 → R2 → R1
```

This ensures correct key detection without changing wiring.

---

## 🔌 Hardware Configuration

### 🔹 STM32 Pin Mapping

| Component      | Pins    |
| -------------- | ------- |
| SSD (a–g, dp)  | PA0–PA7 |
| Keypad Rows    | PB4–PB7 |
| Keypad Columns | PB0–PB2 |

---

### 🔹 7-Segment Mapping

| Segment | MCU Pin |
| ------- | ------- |
| a       | PA7     |
| b       | PA6     |
| c       | PA5     |
| d       | PA4     |
| e       | PA3     |
| f       | PA2     |
| g       | PA1     |
| dp      | PA0     |

---

## 🧪 Proteus Simulation

📁 Located in:

```
/Proteus
```

### ▶️ Steps to Run:

1. Open `.pdsprj` file in Proteus
2. Ensure `.hex` file path is correct
3. Click **Run Simulation**

---

## 📷 Simulation Output

### 🔹 Working Circuit

![Circuit](./output1.png)

### 🔹 Keypad Input Example

![Output](./output2.png)

---

## 🛠️ Software Used

* STM32CubeIDE
* HAL Drivers
* Proteus 8 Professional

---

## ⚙️ How to Build & Run

1. Open project in STM32CubeIDE
2. Build project
3. Generate `.hex` file
4. Load `.hex` into Proteus
5. Run simulation

---

## 🚀 Project Structure

```
STM32-Keypad-SSD/
│
├── Core/
├── Drivers/
├── Proteus/
│   ├── project.pdsprj
│   ├── project.hex
│
├── LED.ioc
├── .gitignore
├── README.md
```

---

## 📌 Key Learning Outcomes

* GPIO interfacing in STM32
* Matrix keypad scanning logic
* Segment mapping for display
* Debugging hardware-software mismatch
* Embedded system simulation

---

## 💡 Future Improvements

* Multi-digit display
* Password-based system
* LCD integration
* Interrupt-based keypad

---

## 👨‍💻 Contributors

- [Bhumi Singh](https://github.com/Bhumi-singh)
- [Bhumi Deole](https://github.com/username-here)

---


