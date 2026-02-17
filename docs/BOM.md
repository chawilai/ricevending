# Bill of Materials (BOM) - Prototype (3 Channels)

รายการอุปกรณ์สำหรับสร้างตู้ต้นแบบ 3 ช่องจ่าย (ข้าว 2 + ถั่ว 1)

## 1. Electronics & Control (หัวใจหลัก)
| Item | Qty | Est. Price | Note |
|------|-----|------------|------|
| **ESP32 Development Board** (30/38 pin) | 1 | 150 ฿ | ตัวควบคุมหลัก (Brain) |
| **Stepper Motor NEMA 17** (High Torque) | 3 | 900 ฿ (300x3) | แรงบิดสูง คุมรอบแม่นยำกว่า DC Gear |
| **Motor Driver Module A4988 / DRV8825** | 3 | 150 ฿ (50x3) | ขับ Stepper (ต้องใช้คู่กับ Capacitor 100uF) |
| **Expansion Board (CNC Shield V3)** | 1 | 80 ฿ | *Optional* เพื่อความง่ายในการ wiring กับ UNO/ESP |
| **Switching Power Supply 12V 10A** | 1 | 350 ฿ | จ่ายไฟให้ Motor และระบบ |
| **DC Buck Converter (LM2596)** | 1 | 40 ฿ | แปลง 12V -> 5V เลี้ยง ESP32 |

## 2. Sensors & Input (ตาและหู)
| Item | Qty | Est. Price | Note |
|------|-----|------------|------|
| **Multi-Coin Acceptor** (รับเหรียญได้ทุกแบบ) | 1 | 850 ฿ | ส่งสัญญาณ Pulse เข้า ESP32 |
| **Load Cell 1kg/5kg + HX711 Module** | 1 | 120 ฿ | ชั่งน้ำหนักถุงขณะรองรับ (Auto-tare) |
| **LCD Display 2004 (I2C)** | 1 | 150 ฿ | จอใหญ่ 4 บรรทัด แสดงเมนู/ราคา |
| **Push Buttons (Arcade Type)** | 4 | 100 ฿ | ปุ่มเลือกสินค้า (ใหญ่ๆ กดง่าย) |
| **Ultrasonic Sensor (HC-SR04)** | 3 | 90 ฿ (30x3) | เช็คระดับของในถัง (แจ้งเตือนเมื่อใกล้หมด) |

## 3. Mechanics & Structure (ร่างกาย)
| Item | Qty | Est. Price | Note |
|------|-----|------------|------|
| **3D Printed Auger Screw (เกลียวสว่าน)** | 3 | (Print เอง) | ออกแบบให้พอดีกับท่อ PVC 2-3 นิ้ว |
| **ท่อ PVC / Acrylic Tube (ใส)** | 3 | 300 ฿ | ทำช่องใส่ข้าว (Hopper) |
| **โครงตู้ (เหล็กฉาก/ไม้อัด)** | 1 | 1,000 ฿ | หาวัสดุในพื้นที่ได้ |
| **Coupling (ข้อต่อแกน)** | 3 | 150 ฿ | ต่อแกน Motor เข้ากับเกลียว |

## 4. Consumables
- สายไฟ (AWG 22-24)
- Breadboard / PCB ไข่ปลา
- Nut & Bolt (M3, M4)

---
**Total Estimated Budget:** ~4,000 - 5,000 THB (ไม่รวมค่าแรงและ 3D Printer)
