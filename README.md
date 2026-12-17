# Project 01418113 (Comsci) — ระบบจัดการห้องสมุด (ไฟล์เดียวจบ)

โปรเจคภาษา C++ ตามแนวคิด Object-Oriented Programming (OOP) สำหรับรายวิชา **01418113** รวมโค้ดทั้งหมดไว้ในไฟล์ `main.cpp` ไฟล์เดียวเพื่อให้เปิด แก้ไข คอมไพล์ และส่งงานได้ง่ายที่สุด

## สมาชิกกลุ่ม (ไม่เกิน 3 คน ใน LAB เดียวกัน)
1. รหัสนิสิต `...` ชื่อ-สกุล `...` (Lab `...`)
2. รหัสนิสิต `...` ชื่อ-สกุล `...` (Lab `...`)
3. รหัสนิสิต `...` ชื่อ-สกุล `...` (Lab `...`)

---

## ตารางตรวจสอบเงื่อนไขโปรเจค (Checklist ตามสไลด์)

| ข้อ | เงื่อนไข | รายละเอียดใน `main.cpp` |
|---|---|---|
| 1 | กลุ่มละอย่างมาก 3 คน ใน LAB เดียวกัน | ระบุในคอมเมนต์หัวไฟล์ `main.cpp` |
| 2 | เขียนโปรแกรมเป็น OOP | ใช้ Encapsulation, Abstraction (`virtual`), Polymorphism |
| 3 | สร้าง `class` อย่างน้อย 3 คลาส | มี **4 คลาส**: `LibraryItem`, `Book`, `EBook`, `LibraryManager` |
| 4 | สร้าง method โดยใช้ Scope resolution operator (`::`) อย่างน้อย 2 ครั้ง | นิยามเมธอดนอกคลาสด้วย `::` (เช่น `LibraryItem::displayInfo`, `Book::calculateLateFee`, `EBook::displayInfo`, `LibraryManager::loadFromFile` รวมถึงเรียก `LibraryItem::displayInfo()`) |
| 5 | ใช้ Overloading อย่างน้อย 2 ครั้ง | 1) `LibraryItem::calculateLateFee(int)` vs `calculateLateFee(int, double)`<br>2) `LibraryManager::searchItem(int)` vs `searchItem(const std::string&)`<br>3) Operator Overloading (`==` และ `<<`) |
| 6 | ใช้ Inheritance อย่างน้อย 2 ครั้ง | 1) `class Book : public LibraryItem`<br>2) `class EBook : public LibraryItem` |
| 7 | เขียนหรืออ่านข้อมูลจากไฟล์ `.txt` อย่างน้อย 1 ไฟล์ | อ่าน/เขียนไฟล์ `library_data.txt` |

---

## ไฟล์ในโปรเจค
- `main.cpp` — โค้ดโปรแกรมทั้งหมด
- `library_data.txt` — ไฟล์ข้อมูลตัวอย่างสำหรับอ่าน/เขียน
- `main.exe` — ไฟล์โปรแกรมที่คอมไพล์พร้อมรันแล้ว

## วิธีรัน
- ดับเบิลคลิก `main.exe` หรือรันใน VS Code Terminal:
  ```powershell
  g++ -std=c++17 -static main.cpp -o main.exe
  .\main.exe
  ```
- หรือเปิด `main.cpp` แล้วกดปุ่ม Play (Run C/C++ File) บน VS Code / กด `F11` ใน Dev-C++ ได้เลยทันที
