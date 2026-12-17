/*
 * โปรเจควิชา 01418113 (Comsci) - ระบบจัดการห้องสมุด (OOP Library Management System)
 * สมาชิกกลุ่ม (ไม่เกิน 3 คน ใน LAB เดียวกัน):
 *   1. [รหัสนิสิต] [ชื่อ-สกุล] - Lab [หมู่เรียน]
 *   2. [รหัสนิสิต] [ชื่อ-สกุล] - Lab [หมู่เรียน]
 *   3. [รหัสนิสิต] [ชื่อ-สกุล] - Lab [หมู่เรียน]
 *
 * สรุปเงื่อนไข OOP ที่ครบในไฟล์เดียว:
 *   - Class (4 คลาส): LibraryItem, Book, EBook, LibraryManager
 *   - Inheritance (2 ครั้ง): Book : public LibraryItem และ EBook : public LibraryItem
 *   - Scope Resolution (::): นิยามเมธอดนอกคลาสด้วย ClassName::method() และเรียก LibraryItem::displayInfo()
 *   - Overloading (3 จุด): calculateLateFee(), searchItem(), operator== และ operator<<
 *   - File I/O (.txt): อ่านและเขียนไฟล์ library_data.txt
 */

#include <algorithm>
#include <cctype>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

// ============================================================================
// คลาสที่ 1: LibraryItem (Base Class)
// ============================================================================
class LibraryItem {
protected:
    int id;
    std::string title;
    std::string author;
    bool borrowed;

public:
    LibraryItem(int id, const std::string& title, const std::string& author, bool borrowed = false)
        : id(id), title(title), author(author), borrowed(borrowed) {}

    virtual ~LibraryItem() = default;

    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    bool isBorrowed() const { return borrowed; }
    void setBorrowed(bool status) { borrowed = status; }

    virtual std::string getItemType() const = 0;
    virtual std::string getItemTypeThai() const = 0;
    virtual std::string toFileString() const = 0;

    // เมธอดที่จะนิยามนอกคลาสด้วย Scope Resolution Operator (::)
    virtual void displayInfo() const;

    // Method Overloading #1: คำนวณค่าปรับ (อัตราปกติ vs ส่วนลดสมาชิก)
    virtual double calculateLateFee(int daysLate) const;
    double calculateLateFee(int daysLate, double discountPercent) const;

    // Operator Overloading: เปรียบเทียบ ID และแสดงผลผ่าน <<
    bool operator==(int targetId) const { return id == targetId; }
    friend std::ostream& operator<<(std::ostream& os, const LibraryItem& item);
};

// นิยามเมธอดนอกคลาสโดยใช้ :: (Scope Resolution Operator)
void LibraryItem::displayInfo() const {
    std::cout << "[" << getItemTypeThai() << "] "
              << "รหัส: " << id
              << " | ชื่อเรื่อง: " << title
              << " | ผู้แต่ง: " << author
              << " | สถานะ: " << (borrowed ? "ถูกยืมแล้ว" : "พร้อมยืม");
}

double LibraryItem::calculateLateFee(int daysLate) const {
    return (daysLate > 0) ? daysLate * 5.0 : 0.0;
}

double LibraryItem::calculateLateFee(int daysLate, double discountPercent) const {
    double baseFee = calculateLateFee(daysLate);
    if (discountPercent < 0.0) discountPercent = 0.0;
    if (discountPercent > 100.0) discountPercent = 100.0;
    return baseFee * (1.0 - discountPercent / 100.0);
}

std::ostream& operator<<(std::ostream& os, const LibraryItem& item) {
    os << "[" << item.getItemTypeThai() << "] "
       << "รหัส: " << item.id
       << " | ชื่อเรื่อง: " << item.title
       << " | ผู้แต่ง: " << item.author
       << " | สถานะ: " << (item.borrowed ? "ถูกยืมแล้ว" : "พร้อมยืม");
    return os;
}

// ============================================================================
// คลาสที่ 2: Book (Inheritance #1 - สืบทอดจาก LibraryItem)
// ============================================================================
class Book : public LibraryItem {
private:
    int shelfFloor;

public:
    Book(int id, const std::string& title, const std::string& author,
         int shelfFloor, bool borrowed = false)
        : LibraryItem(id, title, author, borrowed), shelfFloor(shelfFloor) {}

    std::string getItemType() const override { return "BOOK"; }
    std::string getItemTypeThai() const override { return "หนังสือเล่ม"; }

    using LibraryItem::calculateLateFee;
    double calculateLateFee(int daysLate) const override;
    void displayInfo() const override;
    std::string toFileString() const override;
};

double Book::calculateLateFee(int daysLate) const {
    return (daysLate > 0) ? daysLate * 10.0 : 0.0; // ค่าปรับวันละ 10 บาท
}

void Book::displayInfo() const {
    LibraryItem::displayInfo(); // เรียกเมธอดคลาสแม่ผ่าน ::
    std::cout << " | ชั้นวาง: ชั้น " << shelfFloor << '\n';
}

std::string Book::toFileString() const {
    std::ostringstream oss;
    oss << getItemType() << "|" << id << "|" << title << "|" << author << "|"
        << (borrowed ? "Borrowed" : "Available") << "|" << shelfFloor;
    return oss.str();
}

// ============================================================================
// คลาสที่ 3: EBook (Inheritance #2 - สืบทอดจาก LibraryItem)
// ============================================================================
class EBook : public LibraryItem {
private:
    double fileSizeMB;

public:
    EBook(int id, const std::string& title, const std::string& author,
          double fileSizeMB, bool borrowed = false)
        : LibraryItem(id, title, author, borrowed), fileSizeMB(fileSizeMB) {}

    std::string getItemType() const override { return "EBOOK"; }
    std::string getItemTypeThai() const override { return "อีบุ๊ก"; }

    using LibraryItem::calculateLateFee;
    double calculateLateFee(int daysLate) const override;
    void displayInfo() const override;
    std::string toFileString() const override;
};

double EBook::calculateLateFee(int daysLate) const {
    return (daysLate > 0) ? daysLate * 2.5 : 0.0; // ค่าปรับวันละ 2.5 บาท
}

void EBook::displayInfo() const {
    LibraryItem::displayInfo(); // เรียกเมธอดคลาสแม่ผ่าน ::
    std::cout << std::fixed << std::setprecision(1)
              << " | ขนาดไฟล์: " << fileSizeMB << " MB\n";
}

std::string EBook::toFileString() const {
    std::ostringstream oss;
    oss << getItemType() << "|" << id << "|" << title << "|" << author << "|"
        << (borrowed ? "Borrowed" : "Available") << "|"
        << std::fixed << std::setprecision(1) << fileSizeMB;
    return oss.str();
}

// ============================================================================
// คลาสที่ 4: LibraryManager (จัดการข้อมูล ค้นหา ยืม-คืน และไฟล์ .txt)
// ============================================================================
class LibraryManager {
private:
    std::vector<std::unique_ptr<LibraryItem>> items;
    std::string dataFilePath;

    static std::string sanitizeText(const std::string& input) {
        std::string clean = input;
        std::replace(clean.begin(), clean.end(), '|', '/');
        return clean;
    }

    static std::string toLowerCase(const std::string& text) {
        std::string result = text;
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        return result;
    }

public:
    explicit LibraryManager(const std::string& dataFilePath) : dataFilePath(dataFilePath) {}

    int getItemCount() const { return static_cast<int>(items.size()); }

    bool addBook(int id, const std::string& title, const std::string& author, int shelfFloor);
    bool addEBook(int id, const std::string& title, const std::string& author, double fileSizeMB);
    void displayAllItems() const;

    // Method Overloading #2: ค้นหาด้วย ID (int) หรือคำค้น (string)
    LibraryItem* searchItem(int id) const;
    std::vector<LibraryItem*> searchItem(const std::string& keyword) const;

    bool borrowItem(int id);
    bool returnItem(int id, int daysLate, bool hasMemberDiscount);
    bool loadFromFile();
    bool saveToFile() const;
};

bool LibraryManager::addBook(int id, const std::string& title, const std::string& author, int shelfFloor) {
    if (searchItem(id) != nullptr) return false;
    items.push_back(std::make_unique<Book>(id, sanitizeText(title), sanitizeText(author), shelfFloor));
    saveToFile();
    return true;
}

bool LibraryManager::addEBook(int id, const std::string& title, const std::string& author, double fileSizeMB) {
    if (searchItem(id) != nullptr) return false;
    items.push_back(std::make_unique<EBook>(id, sanitizeText(title), sanitizeText(author), fileSizeMB));
    saveToFile();
    return true;
}

void LibraryManager::displayAllItems() const {
    if (items.empty()) {
        std::cout << "ยังไม่มีรายการหนังสือในระบบ\n";
        return;
    }
    std::cout << "\n--- รายการหนังสือทั้งหมดในห้องสมุด (" << items.size() << " รายการ) ---\n";
    for (const auto& item : items) {
        item->displayInfo();
    }
}

LibraryItem* LibraryManager::searchItem(int id) const {
    for (const auto& item : items) {
        if (*item == id) return item.get();
    }
    return nullptr;
}

std::vector<LibraryItem*> LibraryManager::searchItem(const std::string& keyword) const {
    std::vector<LibraryItem*> results;
    std::string lowerKeyword = toLowerCase(keyword);
    if (lowerKeyword.empty()) return results;

    for (const auto& item : items) {
        if (toLowerCase(item->getTitle()).find(lowerKeyword) != std::string::npos ||
            toLowerCase(item->getAuthor()).find(lowerKeyword) != std::string::npos) {
            results.push_back(item.get());
        }
    }
    return results;
}

bool LibraryManager::borrowItem(int id) {
    LibraryItem* item = searchItem(id);
    if (item == nullptr) {
        std::cout << "ไม่พบรายการรหัส " << id << "\n";
        return false;
    }
    if (item->isBorrowed()) {
        std::cout << "ไม่สามารถยืมได้: \"" << item->getTitle() << "\" ถูกยืมไปแล้ว\n";
        return false;
    }
    item->setBorrowed(true);
    saveToFile();
    std::cout << "ยืมสำเร็จ: " << *item << '\n';
    return true;
}

bool LibraryManager::returnItem(int id, int daysLate, bool hasMemberDiscount) {
    LibraryItem* item = searchItem(id);
    if (item == nullptr) {
        std::cout << "ไม่พบรายการรหัส " << id << "\n";
        return false;
    }
    if (!item->isBorrowed()) {
        std::cout << "รายการ \"" << item->getTitle() << "\" ยังไม่ได้ถูกยืมอยู่ในขณะนี้\n";
        return false;
    }
    item->setBorrowed(false);
    double fee = hasMemberDiscount
                     ? item->calculateLateFee(daysLate, 20.0)
                     : item->calculateLateFee(daysLate);
    saveToFile();
    std::cout << "คืนสำเร็จ: " << *item << '\n';
    std::cout << std::fixed << std::setprecision(2)
              << "ค่าปรับ (" << (hasMemberDiscount ? "สมาชิกส่วนลด 20%" : "อัตราปกติ")
              << "): " << fee << " บาท\n";
    return true;
}

bool LibraryManager::loadFromFile() {
    std::ifstream inFile(dataFilePath);
    if (!inFile.is_open()) return false;

    items.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string type, idStr, title, author, status, extra;
        if (!std::getline(ss, type, '|') || !std::getline(ss, idStr, '|') ||
            !std::getline(ss, title, '|') || !std::getline(ss, author, '|') ||
            !std::getline(ss, status, '|') || !std::getline(ss, extra, '|')) {
            continue;
        }
        try {
            int id = std::stoi(idStr);
            bool borrowed = (status == "Borrowed" || status == "ถูกยืมแล้ว");
            if (type == "BOOK") {
                items.push_back(std::make_unique<Book>(id, title, author, std::stoi(extra), borrowed));
            } else if (type == "EBOOK") {
                items.push_back(std::make_unique<EBook>(id, title, author, std::stod(extra), borrowed));
            }
        } catch (const std::exception&) {
            continue;
        }
    }
    return true;
}

bool LibraryManager::saveToFile() const {
    std::ofstream outFile(dataFilePath);
    if (!outFile.is_open()) return false;
    for (const auto& item : items) {
        outFile << item->toFileString() << '\n';
    }
    return true;
}

// ============================================================================
// ฟังก์ชันช่วยรับค่าและเมนูหลัก (Main Program)
// ============================================================================
namespace {

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

bool readInt(const std::string& prompt, int& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return false;
        line = trim(line);
        try {
            size_t pos = 0;
            int val = std::stoi(line, &pos);
            if (pos == line.size()) {
                outValue = val;
                return true;
            }
        } catch (const std::exception&) {}
        std::cout << "กรุณากรอกเป็นตัวเลขจำนวนเต็มให้ถูกต้อง\n";
    }
}

bool readDouble(const std::string& prompt, double& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return false;
        line = trim(line);
        try {
            size_t pos = 0;
            double val = std::stod(line, &pos);
            if (pos == line.size()) {
                outValue = val;
                return true;
            }
        } catch (const std::exception&) {}
        std::cout << "กรุณากรอกเป็นตัวเลขให้ถูกต้อง\n";
    }
}

bool readNonEmptyLine(const std::string& prompt, std::string& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return false;
        line = trim(line);
        if (!line.empty()) {
            outValue = line;
            return true;
        }
        std::cout << "ข้อมูลห้ามว่าง กรุณากรอกใหม่อีกครั้ง\n";
    }
}

void printMenu() {
    std::cout << "\n========================================\n"
              << "   ระบบจัดการห้องสมุด (01418113 OOP)\n"
              << "========================================\n"
              << "1. แสดงรายการหนังสือทั้งหมด\n"
              << "2. เพิ่มหนังสือเล่ม (Book)\n"
              << "3. เพิ่มหนังสืออิเล็กทรอนิกส์ (E-Book)\n"
              << "4. ค้นหาด้วยรหัสหนังสือ (ID)\n"
              << "5. ค้นหาด้วยคำค้น (ชื่อเรื่อง / ผู้แต่ง)\n"
              << "6. ยืมหนังสือ\n"
              << "7. คืนหนังสือ และคำนวณค่าปรับ\n"
              << "8. บันทึกข้อมูลลงไฟล์ (.txt)\n"
              << "0. ออกจากโปรแกรม\n"
              << "----------------------------------------\n";
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const std::string dataFile = "library_data.txt";
    LibraryManager manager(dataFile);

    if (manager.loadFromFile()) {
        std::cout << "โหลดข้อมูลสำเร็จจำนวน " << manager.getItemCount()
                  << " รายการ จากไฟล์ \"" << dataFile << "\"\n";
    } else {
        std::cout << "ไม่พบไฟล์ \"" << dataFile << "\" เริ่มต้นด้วยคลังหนังสือว่าง\n";
    }

    int choice = -1;
    while (true) {
        printMenu();
        if (!readInt("เลือกเมนู (0-8): ", choice)) break;

        if (choice == 0) {
            if (manager.saveToFile()) {
                std::cout << "บันทึกข้อมูลลงไฟล์ \"" << dataFile << "\" เรียบร้อยแล้ว ขอบคุณที่ใช้งาน!\n";
            } else {
                std::cout << "คำเตือน: ไม่สามารถบันทึกข้อมูลลงไฟล์ \"" << dataFile << "\" ได้\n";
            }
            break;
        }

        switch (choice) {
            case 1:
                manager.displayAllItems();
                break;
            case 2: {
                int id = 0, floor = 0;
                std::string title, author;
                if (!readInt("กรอกรหัสหนังสือ (ID): ", id) ||
                    !readNonEmptyLine("กรอกชื่อเรื่อง: ", title) ||
                    !readNonEmptyLine("กรอกชื่อผู้แต่ง: ", author) ||
                    !readInt("กรอกชั้นวาง (เลขชั้น): ", floor)) {
                    return 0;
                }
                if (manager.addBook(id, title, author, floor)) {
                    std::cout << "เพิ่มหนังสือเล่มและบันทึกลงไฟล์เรียบร้อยแล้ว\n";
                } else {
                    std::cout << "เพิ่มไม่สำเร็จ: รหัส " << id << " มีอยู่ในระบบแล้ว\n";
                }
                break;
            }
            case 3: {
                int id = 0;
                double sizeMB = 0.0;
                std::string title, author;
                if (!readInt("กรอกรหัสอีบุ๊ก (ID): ", id) ||
                    !readNonEmptyLine("กรอกชื่อเรื่อง: ", title) ||
                    !readNonEmptyLine("กรอกชื่อผู้แต่ง: ", author) ||
                    !readDouble("กรอกขนาดไฟล์ (MB): ", sizeMB)) {
                    return 0;
                }
                if (manager.addEBook(id, title, author, sizeMB)) {
                    std::cout << "เพิ่มอีบุ๊กและบันทึกลงไฟล์เรียบร้อยแล้ว\n";
                } else {
                    std::cout << "เพิ่มไม่สำเร็จ: รหัส " << id << " มีอยู่ในระบบแล้ว\n";
                }
                break;
            }
            case 4: {
                int id = 0;
                if (!readInt("กรอกรหัสที่ต้องการค้นหา: ", id)) return 0;
                LibraryItem* found = manager.searchItem(id);
                if (found != nullptr) {
                    std::cout << "พบข้อมูล: ";
                    found->displayInfo();
                } else {
                    std::cout << "ไม่พบรายการรหัส " << id << "\n";
                }
                break;
            }
            case 5: {
                std::string keyword;
                if (!readNonEmptyLine("กรอกคำค้น (ชื่อเรื่อง/ผู้แต่ง): ", keyword)) return 0;
                std::vector<LibraryItem*> matches = manager.searchItem(keyword);
                if (matches.empty()) {
                    std::cout << "ไม่พบรายการที่ตรงกับคำค้น\n";
                } else {
                    std::cout << "พบข้อมูลทั้งหมด " << matches.size() << " รายการ:\n";
                    for (const LibraryItem* item : matches) {
                        item->displayInfo();
                    }
                }
                break;
            }
            case 6: {
                int id = 0;
                if (!readInt("กรอกรหัสหนังสือที่ต้องการยืม: ", id)) return 0;
                manager.borrowItem(id);
                break;
            }
            case 7: {
                int id = 0, daysLate = 0, memberFlag = 0;
                if (!readInt("กรอกรหัสหนังสือที่ต้องการคืน: ", id) ||
                    !readInt("จำนวนวันที่คืนเกินกำหนด (ใส่ 0 หากคืนตรงเวลา): ", daysLate) ||
                    !readInt("ใช้สิทธิ์ส่วนลดสมาชิกหรือไม่? (1 = ใช่, 0 = ไม่ใช่): ", memberFlag)) {
                    return 0;
                }
                manager.returnItem(id, daysLate, memberFlag == 1);
                break;
            }
            case 8:
                if (manager.saveToFile()) {
                    std::cout << "บันทึกข้อมูลลงไฟล์ \"" << dataFile << "\" เรียบร้อยแล้ว\n";
                } else {
                    std::cout << "เกิดข้อผิดพลาด: ไม่สามารถเขียนลงไฟล์ \"" << dataFile << "\" ได้\n";
                }
                break;
            default:
                std::cout << "ตัวเลือกไม่ถูกต้อง กรุณาเลือก 0-8\n";
                break;
        }
    }

    return 0;
}
