# 🌱 Smart Irrigation and Water Management through SMS using GSM Module

This ARM mini-project automates irrigation by monitoring soil moisture and controlling a water pump.  
A GSM module (SIM900D) is used to send SMS alerts and allow remote monitoring.  
The system ensures efficient water management by turning the motor ON when soil is dry and OFF when soil is wet.  

---

## 📷 Circuit Diagram
![Circuit Diagram](schematics/SMART_IRRIGATION_CIRCUIT_DIAGRAM.png)

---

## ✨ Features
- Soil moisture sensing (dry/wet detection)
- Automatic motor ON/OFF control
- SMS alerts sent to a registered mobile number
- ARM7 (LPC2148) microcontroller
- LCD 16x2 display for real-time status

---

## 🛠️ Hardware Used
- ARM7 LPC2148 Microcontroller  
- GSM Module (SIM900D)  
- Soil Moisture Sensor  
- Relay & Water Pump  
- LCD 16x2 Display  
- Power Supply  

---

## 💻 Software Tools
- **Keil uVision** → Embedded C programming  
- **Proteus** → Circuit simulation  
- **Flash Magic / Programmer** → To flash code into LPC2148  

---

## 📂 Folder Structure
```
Smart-Irrigation-GSM/
├── src/
│   ├── main.c        # Main project code
│   ├── UART.h        # UART header
│   ├── LCD.h         # LCD header
├── schematics/
│   └── SMART_IRRIGATION_CIRCUIT_DIAGRAM.png
├── README.md         # Project documentation
└── LICENSE           # (optional) License file
```

---

## 🚀 How It Works
1. The soil moisture sensor checks the moisture level.  
2. If soil is **dry**, the pump is **turned ON**, and an SMS "SOIL DRY: Motor ON" is sent.  
3. If soil is **wet**, the pump is **turned OFF**, and an SMS "SOIL WET: Motor OFF" is sent.  
4. The LCD displays the soil condition and motor status.  

---

## 📜 Example Code Snippet
```c
if ((((IOPIN1 >> SM) & 1) == 0) && (flag == 1))
{
    IOCLR1 = Motor;    // Motor OFF
    GSM_Sentmsg("SOIL WET: Motor OFF");
}
else
{
    IOSET1 = Motor;    // Motor ON
    GSM_Sentmsg("SOIL DRY: Motor ON");
}
```

---

## 👨‍💻 Author
- **Goutham Gandhi S**  
- ARM Mini Project (Embedded Systems Lab)  

---

## 📜 License
This project is licensed under the MIT License.
