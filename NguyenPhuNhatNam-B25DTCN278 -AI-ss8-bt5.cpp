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

// Danh sách sinh viên
vector<SinhVien> dsSinhVien;

/**
 * Tìm kiếm sinh viên theo mã sinh viên.
 *
 * @param id Mã sinh viên cần tìm.
 * @return Con trỏ tới đối tượng SinhVien nếu tìm thấy, nullptr nếu không tồn tại.
 */
SinhVien* findStudentById(const string &id) {
    // Nếu mã rỗng thì coi như không hợp lệ
    if (id.empty()) {
        return nullptr;
    }

    for (size_t i = 0; i < dsSinhVien.size(); ++i) {
        if (dsSinhVien[i].maSV == id) {
            return &dsSinhVien[i];
        }
    }
    return nullptr;
}

// Hàm sinh test case cho chức năng tìm kiếm
void testFindStudentById() {
    cout << "===== Test ham findStudentById =====" << endl;

    // Case 1: ID tồn tại
    {
        string id = "SV001";
        SinhVien *sv = findStudentById(id);
        if (sv != nullptr && sv->maSV == id) {
            cout << "Test 1 (ID ton tai) : PASSED - Tim thay " << sv->hoTen << endl;
        } else {
            cout << "Test 1 (ID ton tai) : FAILED - Khong tim thay" << endl;
        }
    }

    // Case 2: ID không tồn tại
    {
        string id = "SV999";
        SinhVien *sv = findStudentById(id);
        if (sv == nullptr) {
            cout << "Test 2 (ID khong ton tai) : PASSED - Khong tim thay nhu mong doi" << endl;
        } else {
            cout << "Test 2 (ID khong ton tai) : FAILED - Tim thay khong mong muon" << endl;
        }
    }

    // Case 3: ID âm (không hợp lệ)
    {
        string id = "-1";
        SinhVien *sv = findStudentById(id);
        if (sv == nullptr) {
            cout << "Test 3 (ID am/khong hop le) : PASSED - Khong tim thay nhu mong doi" << endl;
        } else {
            cout << "Test 3 (ID am/khong hop le) : FAILED - Tim thay khong mong muon" << endl;
        }
    }

    cout << "===== Ket thuc test =====" << endl;
}

// Hàm lưu toàn bộ danh sách sinh viên vào file, 
// mỗi sinh viên 1 dòng, các trường cách nhau bởi dấu phẩy
void saveToFile(string filename) {
    ofstream out(filename.c_str()); // ghi đúng theo tên truyền vào
    if (!out.is_open()) {
        cerr << "Khong mo duoc file de ghi!" << endl;
        return;
    }

    // Duyệt tuần tự từng sinh viên
    for (size_t i = 0; i < dsSinhVien.size(); ++i) {
        const SinhVien &sv = dsSinhVien[i];
        out << sv.maSV  << ","
            << sv.hoTen << ","
            << sv.tuoi  << ","
            << sv.diemTB
            << "\n";
    }

    out.close();
}

int main() {
    // Thêm vài sinh viên mẫu để kiểm tra
    SinhVien sv1;
    sv1.maSV = "SV001";
    sv1.hoTen = "Nguyen Van A";
    sv1.tuoi = 20;
    sv1.diemTB = 3.5f;

    SinhVien sv2;
    sv2.maSV = "SV002";
    sv2.hoTen = "Tran Thi B";
    sv2.tuoi = 21;
    sv2.diemTB = 3.8f;

    dsSinhVien.push_back(sv1);
    dsSinhVien.push_back(sv2);

    // Chạy các test case cho hàm tìm kiếm theo ID
    testFindStudentById();

    // Ghi ra file students.txt trong cùng thư mục
    saveToFile("students.txt");

    cout << "Da ghi danh sach sinh vien vao file students.txt" << endl;
    return 0;
}
