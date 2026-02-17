# Smart Grain Vending Machine (ตู้กดข้าวสาร/ธัญพืช IoT)

**Owner:** คุณอภิวัฒน์ ชาววิไล
**Location:** อ.แม่อาย จ.เชียงใหม่
**Goal:** สร้างตู้จำหน่ายข้าวสารและธัญพืชแบบหยอดเหรียญ/QR เพื่อชุมชน (Micro-portion, Fresh, Low cost)

## 🏗️ Phase 1: MVP Prototype (3 Channels)
**Objective:** ทดสอบระบบกลไกจ่ายข้าว (Auger), ระบบรับเงิน, และ IoT แจ้งเตือน

### 🛠️ Tech Stack
- **MCU:** ESP32 (WiFi + Bluetooth)
- **Actuator:** Stepper Motors (NEMA 17) + Drivers (A4988) ขับแกนเกลียว (Auger)
- **Sensors:** Load Cell (HX711) ชั่งน้ำหนักขณะจ่าย (Real-time weighing)
- **Payment:** Multi-Coin Acceptor (Pulse) + PromptPay QR (Display gen)
- **Display:** LCD 2004 (I2C) or OLED 0.96"

## ⚠️ Critical Cautions (ข้อควรระวังสำคัญ)

### 1. Mechanical Jamming (ข้าวติด)
*   **Risk:** เมล็ดข้าว/ถั่ว แข็งและมีรูปทรงไม่แน่นอน อาจขัดกับเกลียว (Auger) ทำให้มอเตอร์ไหม้หรือเฟืองรูด
*   **Solution:** 
    *   ใช้ฟังก์ชัน `unstuck()` ใน code: หากมอเตอร์หมุนแล้วน้ำหนักไม่ขึ้นใน 2 วินาที ระบบจะถอยหลัง (Reverse) อัตโนมัติ
    *   **Hardware Mod:** ปลายเกลียวส่วนจ่ายออก ควรติดวัสดุนิ่ม (เช่น แปรงขนอ่อน หรือยางซิลิโคน) เพื่อปัดเมล็ดส่วนเกินแทนการบดอัด

### 2. Electrical Noise & Power
*   **Risk:** Stepper Motor สร้างสัญญาณรบกวน (Back EMF) สูงมาก อาจทำให้ ESP32 รีเซ็ต หรือค่า Load Cell แกว่ง
*   **Solution:**
    *   ใส่ **Capacitor 470uF - 1000uF (16V+)** คร่อมที่ขั้วไฟเลี้ยง VMOT ของ Driver A4988 ทุกตัว (ห้ามลืม!)
    *   สายสัญญาณ Load Cell (DT, SCK) ต้องสั้นที่สุดและห่างจากสายมอเตอร์

### 3. Food Safety & Humidity
*   **Risk:** ความชื้นทำให้ข้าวขึ้นรา + ชิ้นงาน 3D Print (PLA) สะสมเชื้อโรคในร่อง Layer
*   **Solution:**
    *   ใช้พลาสติก **PETG** หรือ **ABS** (Food Safe กว่า PLA)
    *   พ่นเคลือบชิ้นงานส่วนสัมผัสอาหารด้วย **Food Grade Epoxy**
    *   ติดตั้ง Silica Gel (ซองกันชื้น) ในถังเก็บข้าว

## 📂 Structure
- `src/` - Source code (Arduino/PlatformIO)
- `docs/` - Circuit diagrams, Flowcharts
- `models/` - 3D print files (Auger, Mounts)

## 📝 Setup Guide
1. **Calibrate Load Cell:**
   *   Upload code with `calibration_factor = 1.0`
   *   Place known weight (e.g. 1kg rice)
   *   Read raw value -> Calculate new factor: `NewFactor = Reading / KnownWeight`
   *   Update `main.cpp`
2. **Adjust Motor Steps:**
   *   Tune `targetSteps` in `dispenseItem()` to match your auger pitch (how many grams per turn?)
