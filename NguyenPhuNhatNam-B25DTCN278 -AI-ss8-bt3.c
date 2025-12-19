#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct SinhVien {
    string maSV;
    string hoTen;
    int tuoi;
    float diemTB;
};

// Danh sách sinh viên mẫu
vector<SinhVien> dsSinhVien;

// Hàm lưu toàn bộ danh sách sinh viên vào file, 
// mỗi sinh viên 1 dòng, các trường cách nhau bởi dấu phẩy
void saveToFile(const string &filename) {
    ofstream out("students.txt"); // hoặc dùng: ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Khong mo duoc file de ghi!" << endl;
        return;
    }

    for (const auto &sv : dsSinhVien) {
        out << sv.maSV  << ","
            << sv.hoTen << ","
            << sv.tuoi  << ","
            << sv.diemTB
            << "\n";
    }

    out.close();
}

// Hàm main minh họa cách dùng
int main() {
    // Thêm vài sinh viên mẫu
    dsSinhVien.push_back({"SV001", "Nguyen Van A", 20, 3.5f});
    dsSinhVien.push_back({"SV002", "Tran Thi B", 21, 3.8f});

    // Ghi ra file
    saveToFile("students.txt");

    cout << "Da ghi danh sach sinh vien vao file students.txt" << endl;
    return 0;
}
