# 🔐 Door Locker Security System

A secure, password-based door access control system built with dual TM4C123GH6PM microcontrollers featuring advanced security protocols and modular architecture.

![System Status](https://img.shields.io/badge/Status-Complete-brightgreen)
![Platform](https://img.shields.io/badge/Platform-TM4C123GH6PM-blue)
![Language](https://img.shields.io/badge/Language-C-orange)
![Architecture](https://img.shields.io/badge/Architecture-Dual_ECU-purple)

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Architecture](#-system-architecture)
- [Hardware Requirements](#-hardware-requirements)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [Usage](#-usage)
- [Security Features](#-security-features)
- [Testing Results](#-testing-results)
- [Resources](#-resources)
- [Contributors](#-contributors)

## 🎯 Overview

This project implements a comprehensive door security system using two TM4C123GH6PM microcontrollers in a distributed architecture. The system provides secure access control through password authentication, featuring automatic lockout protection, configurable timing, and persistent storage.

### Key Highlights
- **Dual-ECU Architecture**: Separate HMI and Control units for improved modularity
- **Advanced Security**: 3-attempt lockout with alarm system
- **Persistent Storage**: EEPROM-based password and configuration storage
- **User-Friendly Interface**: LCD display with keypad input and RGB status indicators
- **Configurable Timing**: Potentiometer-controlled door hold duration (5-30 seconds)

## ✨ Features

### 🔒 Security Features
- Password-based authentication (5-digit numeric)
- Three-attempt lockout with 14-second alarm
- Secure EEPROM storage with magic key validation
- Password change functionality with verification
- Real-time status feedback via RGB LED

### 🖥️ User Interface
- 16x2 LCD display for system feedback
- 4x4 matrix keypad for input
- Advanced input handling (backspace, clear, abort)
- Password masking for security
- Intuitive menu navigation

### ⚙️ System Control
- Automated door operation (open → hold → close)
- Configurable hold duration via potentiometer
- Motor control with H-bridge driver
- Buzzer alarm system
- Status LED indicators

## 🏗️ System Architecture

The system follows a strict three-layer software architecture:

```
┌─────────────────────────────────────────────────────────┐
│                 Application Layer                       │
│  ┌─────────────────┐    ┌─────────────────────────────┐ │
│  │   HMI_ECU       │    │      Control_ECU            │ │
│  │   (Tiva C1)     │◄──►│      (Tiva C2)              │ │
│  └─────────────────┘    └─────────────────────────────┘ │
└─────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────┐
│              Hardware Abstraction Layer (HAL)           │
│  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────────┐    │
│  │ Keypad  │ │   LCD   │ │  Motor  │ │   Buzzer    │    │
│  └─────────┘ └─────────┘ └─────────┘ └─────────────┘    │
└─────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────┐
│        Microcontroller Abstraction Layer (MCAL)         │
│  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────────┐    │
│  │   DIO   │ │  UART   │ │   ADC   │ │   EEPROM    │    │
│  └─────────┘ └─────────┘ └─────────┘ └─────────────┘    │
└─────────────────────────────────────────────────────────┘
```

### ECU Responsibilities

| **HMI_ECU (Tiva C1)** | **Control_ECU (Tiva C2)** |
|------------------------|----------------------------|
| 🖥️ User Interface Management | 🔐 Security Logic & Authentication |
| ⌨️ Keypad Input Processing | 🚪 Motor Control & Door Operations |
| 📺 LCD Display Control | 🔊 Buzzer Alarm System |
| 🎛️ Potentiometer Reading | 💾 EEPROM Data Management |
| 💡 RGB LED Status | 🔒 System Lockout Control |

## 🛠️ Hardware Requirements

### Microcontrollers
- 2x TM4C123GH6PM (Tiva C) Development Boards

### HMI_ECU Components (Tiva C1)
- 16x2 Character LCD Display
- 4x4 Matrix Keypad
- Potentiometer (10kΩ)
- RGB LED Module

### Control_ECU Components (Tiva C2)
- DC Motor with H-Bridge Driver
- Buzzer Module
- Status LEDs
- EEPROM (Internal)

### Communication
- UART1 Cross-connection (115,200 baud, 8N1)

## 📁 Project Structure

```
Door-Locker-Security-System/
├── Tiva C1/                    # HMI_ECU Implementation
│   ├── HMI_ECU/               # Main HMI project
│   │   ├── APP/               # Application layer
│   │   ├── HAL/               # Hardware abstraction layer
│   │   │   ├── keypad/        # Keypad driver
│   │   │   ├── lcd/           # LCD driver
│   │   │   └── potentiometer/ # Potentiometer driver
│   │   ├── MCAL/              # Microcontroller abstraction layer
│   │   │   ├── dio/           # GPIO driver
│   │   │   ├── uart/          # UART driver
│   │   │   ├── systick/       # System timer
│   │   │   └── adc/           # ADC driver
│   │   └── main.c             # Main application
│   ├── Keypad Test/           # Keypad driver testing
│   ├── LCD Test/              # LCD driver testing
│   └── Potentiometer Test/    # Potentiometer testing
├── Tiva C2/                   # Control_ECU Implementation
│   ├── Control_ECU/           # Main Control project
│   │   ├── APP/               # Application layer
│   │   ├── HAL/               # Hardware abstraction layer
│   │   │   ├── motor/         # Motor driver
│   │   │   └── buzzer/        # Buzzer driver
│   │   ├── MCAL/              # Microcontroller abstraction layer
│   │   │   ├── dio/           # GPIO driver
│   │   │   ├── uart/          # UART driver
│   │   │   ├── systick/       # System timer
│   │   │   └── eeprom/        # EEPROM driver
│   │   └── main.c             # Main application
│   ├── Motor Test/            # Motor driver testing
│   ├── Buzzer Test/           # Buzzer driver testing
│   └── Eeprom/                # EEPROM testing
└── README.md                  # This file
```

## 🚀 Getting Started

### Prerequisites
- **IAR Embedded Workbench for ARM** (v9.50 or later)
- **TM4C123GH6PM Development Boards** (2x)
- **Hardware components** as listed above

### Installation & Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/Door-Locker-Security-System.git
   cd Door-Locker-Security-System
   ```

2. **Hardware Setup**
   - Wire components according to the connection diagram
   - Connect UART1 cross-connection between ECUs (TX↔RX, RX↔TX)
   - Ensure proper power distribution (5V/3.3V) and grounding

3. **Software Setup**
   - Open `Tiva C1/HMI_ECU/HMI_ECU.eww` in IAR for HMI_ECU
   - Open `Tiva C2/Control_ECU/Control_ECU.eww` in IAR for Control_ECU
   - Build and flash both projects to respective boards

4. **First Boot**
   - Power on both ECUs
   - System will prompt for initial password setup
   - Follow LCD instructions to create your 5-digit password

## 📖 Usage

### Initial Setup
1. **First Boot**: System detects empty EEPROM and enters setup mode
2. **Create Password**: Enter 5-digit numeric password using keypad
3. **Confirm Password**: Re-enter password for verification
4. **Setup Complete**: System saves configuration and becomes operational

### Normal Operation
1. **Enter Password**: Use keypad to input your 5-digit password
2. **Access Granted**: Door opens automatically (3-second opening)
3. **Hold Period**: Door stays open for configured duration (5-30 seconds)
4. **Auto Close**: Door closes automatically (3-second closing)

### Special Functions
- **Change Password**: Access settings menu to update password
- **Adjust Timing**: Use potentiometer to set door hold duration
- **Clear Input**: Press 'C' to clear current input
- **Backspace**: Press 'D' to delete last character
- **Abort**: Press 'A' to cancel current operation

### Status Indicators
| LED Color | Status |
|-----------|--------|
| 🔵 Blue | Access Granted / Door Operation |
| 🔴 Red | Wrong Password / Security Alert |
| 🟢 Green | System Ready |
| 🟡 Yellow | Setup Mode |

## 🔐 Security Features

### Password Protection
- **5-digit numeric passwords** for simplicity and security
- **Password masking** during input (displays asterisks)
- **Secure EEPROM storage** with magic key validation
- **Password change protection** (requires old password verification)

### Lockout System
- **3-attempt limit** before triggering security lockout
- **14-second alarm** with buzzer and LED flashing
- **Automatic reset** after alarm completion
- **Tamper indication** through visual and audible alerts

### Data Integrity
- **Magic key validation** ensures EEPROM data integrity
- **Corruption detection** and automatic recovery
- **Persistent storage** survives power cycles
- **First-boot detection** for initial setup

## 📊 Testing Results

### Unit Testing Results
All hardware drivers tested individually with **100% pass rate**:

| Component | Test Cases | Status |
|-----------|------------|--------|
| Keypad Driver | 6/6 | ✅ PASS |
| LCD Driver | 5/5 | ✅ PASS |
| Motor Control | 4/4 | ✅ PASS |
| Potentiometer | 5/5 | ✅ PASS |
| Buzzer System | 5/5 | ✅ PASS |

### System Integration Testing
Complete system functionality verified with **8/8 test cases passing**:

- ✅ First-time setup and password creation
- ✅ Correct password authentication and door operation
- ✅ Wrong password handling and error display
- ✅ Security lockout after 3 failed attempts
- ✅ Configurable timing via potentiometer
- ✅ Password change functionality
- ✅ Power cycle persistence
- ✅ UART communication reliability

### Performance Metrics
- **Memory Usage**: <6% Flash, <13% RAM utilization
- **Response Time**: <50ms for all user interactions
- **Communication**: 115,200 baud UART with <1% error rate
- **Power Efficiency**: Optimized for continuous operation

### Development Standards
- **MISRA C:2012** compliance for embedded safety
- **Layered architecture** for maintainability
- **Modular design** for reusability
- **Comprehensive testing** for reliability

### Hardware Specifications
- **Platform**: TM4C123GH6PM (ARM Cortex-M4F)
- **Flash Memory**: 256 KB
- **SRAM**: 32 KB
- **EEPROM**: 2 KB
- **Clock**: 80 MHz (PLL enabled)

---

## 📄 License

This project is developed as part of CSE322 Introduction to Embedded Systems course. All rights reserved.

## 🤝 Contributing

This is an academic project. For questions or suggestions, please contact the project team.

---

**Course**: CSE322 Introduction to Embedded Systems  
**Institution**: [Ain Shams University]  
**Date**: December 2025  

⭐ **Star this repository if you found it helpful!**
