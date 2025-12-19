#include <stdio.h>
#include <string.h>

// Hàm tính GPA trung bình
// Tham số:
//   - grades: mảng điểm số (theo thang điểm 4.0 hoặc 10.0)
//   - credits: mảng số tín chỉ tương ứng
//   - n: số lượng môn học
//   - scale: thang điểm (4.0 hoặc 10.0)
// Trả về: GPA trung bình
float calculateGPA(float grades[], int credits[], int n, float scale) {
    if (n <= 0) {
        printf("Lỗi: Số lượng môn học phải lớn hơn 0!\n");
        return 0.0;
    }
    
    float totalPoints = 0.0;  // Tổng điểm (điểm × tín chỉ)
    int totalCredits = 0;      // Tổng số tín chỉ
    
    // Tính tổng điểm và tổng tín chỉ
    for (int i = 0; i < n; i++) {
        if (credits[i] < 0) {
            printf("Cảnh báo: Tín chỉ môn %d không hợp lệ, bỏ qua.\n", i + 1);
            continue;
        }
        totalPoints += grades[i] * credits[i];
        totalCredits += credits[i];
    }
    
    if (totalCredits == 0) {
        printf("Lỗi: Tổng số tín chỉ bằng 0!\n");
        return 0.0;
    }
    
    return totalPoints / totalCredits;
}

// Hàm chuyển đổi điểm từ thang 10 sang thang 4
float convertTo4Scale(float grade10) {
    if (grade10 >= 9.0) return 4.0;
    else if (grade10 >= 8.5) return 3.7;
    else if (grade10 >= 8.0) return 3.5;
    else if (grade10 >= 7.0) return 3.0;
    else if (grade10 >= 6.5) return 2.5;
    else if (grade10 >= 6.0) return 2.0;
    else if (grade10 >= 5.5) return 1.5;
    else if (grade10 >= 5.0) return 1.0;
    else return 0.0;
}

// Hàm tính GPA với điểm thang 10, tự động chuyển sang thang 4
float calculateGPAByLetter(float grades10[], int credits[], int n) {
    if (n <= 0) {
        printf("Lỗi: Số lượng môn học phải lớn hơn 0!\n");
        return 0.0;
    }
    
    float totalPoints = 0.0;
    int totalCredits = 0;
    
    for (int i = 0; i < n; i++) {
        if (credits[i] < 0) {
            printf("Cảnh báo: Tín chỉ môn %d không hợp lệ, bỏ qua.\n", i + 1);
            continue;
        }
        float grade4 = convertTo4Scale(grades10[i]);
        totalPoints += grade4 * credits[i];
        totalCredits += credits[i];
    }
    
    if (totalCredits == 0) {
        printf("Lỗi: Tổng số tín chỉ bằng 0!\n");
        return 0.0;
    }
    
    return totalPoints / totalCredits;
}

// Cấu trúc dữ liệu cho sinh viên
typedef struct {
    char name[50];
    float grades[10];  // Điểm các môn (tối đa 10 môn)
    int credits[10];   // Tín chỉ tương ứng
    int numSubjects;   // Số lượng môn học
} Student;

// Hàm in thông tin sinh viên và GPA
void printStudentGPA(Student student, int studentNumber) {
    printf("\n--- Sinh viên %d: %s ---\n", studentNumber, student.name);
    printf("Số môn học: %d\n", student.numSubjects);
    printf("Chi tiết điểm:\n");
    
    float totalPoints = 0.0;
    int totalCredits = 0;
    
    for (int i = 0; i < student.numSubjects; i++) {
        float grade4 = convertTo4Scale(student.grades[i]);
        printf("  Môn %d: Điểm %.2f (thang 10) -> %.2f (thang 4) | Tín chỉ: %d\n", 
               i + 1, student.grades[i], grade4, student.credits[i]);
        totalPoints += grade4 * student.credits[i];
        totalCredits += student.credits[i];
    }
    
    float gpa = calculateGPAByLetter(student.grades, student.credits, student.numSubjects);
    printf("Tổng tín chỉ: %d\n", totalCredits);
    printf("GPA: %.2f/4.0\n", gpa);
    
    // Xếp loại
    if (gpa >= 3.7) printf("Xếp loại: Xuất sắc (A)\n");
    else if (gpa >= 3.5) printf("Xếp loại: Giỏi (B+)\n");
    else if (gpa >= 3.0) printf("Xếp loại: Khá (B)\n");
    else if (gpa >= 2.5) printf("Xếp loại: Trung bình khá (C+)\n");
    else if (gpa >= 2.0) printf("Xếp loại: Trung bình (C)\n");
    else if (gpa >= 1.5) printf("Xếp loại: Trung bình yếu (D+)\n");
    else if (gpa >= 1.0) printf("Xếp loại: Yếu (D)\n");
    else printf("Xếp loại: Kém (F)\n");
}

// Hàm main để test với 10 sinh viên
int main() {
    printf("========================================\n");
    printf("  TEST CASE: TÍNH GPA CHO 10 SINH VIÊN\n");
    printf("========================================\n");
    
    // Khởi tạo dữ liệu cho 10 sinh viên
    Student students[10];
    
    // Sinh viên 1: Xuất sắc
    strcpy(students[0].name, "Nguyen Van A");
    students[0].grades[0] = 9.5; students[0].credits[0] = 3;
    students[0].grades[1] = 9.0; students[0].credits[1] = 4;
    students[0].grades[2] = 8.5; students[0].credits[2] = 3;
    students[0].grades[3] = 9.2; students[0].credits[3] = 2;
    students[0].numSubjects = 4;
    
    // Sinh viên 2: Giỏi
    strcpy(students[1].name, "Tran Thi B");
    students[1].grades[0] = 8.5; students[1].credits[0] = 3;
    students[1].grades[1] = 8.0; students[1].credits[1] = 4;
    students[1].grades[2] = 8.2; students[1].credits[2] = 3;
    students[1].grades[3] = 7.5; students[1].credits[3] = 2;
    students[1].numSubjects = 4;
    
    // Sinh viên 3: Khá
    strcpy(students[2].name, "Le Van C");
    students[2].grades[0] = 7.5; students[2].credits[0] = 3;
    students[2].grades[1] = 7.0; students[2].credits[1] = 4;
    students[2].grades[2] = 7.8; students[2].credits[2] = 3;
    students[2].grades[3] = 6.5; students[2].credits[3] = 2;
    students[2].numSubjects = 4;
    
    // Sinh viên 4: Trung bình khá
    strcpy(students[3].name, "Pham Thi D");
    students[3].grades[0] = 6.8; students[3].credits[0] = 3;
    students[3].grades[1] = 6.5; students[3].credits[1] = 4;
    students[3].grades[2] = 7.0; students[3].credits[2] = 3;
    students[3].grades[3] = 6.2; students[3].credits[3] = 2;
    students[3].numSubjects = 4;
    
    // Sinh viên 5: Trung bình
    strcpy(students[4].name, "Hoang Van E");
    students[4].grades[0] = 6.2; students[4].credits[0] = 3;
    students[4].grades[1] = 6.0; students[4].credits[1] = 4;
    students[4].grades[2] = 6.5; students[4].credits[2] = 3;
    students[4].grades[3] = 5.8; students[4].credits[3] = 2;
    students[4].numSubjects = 4;
    
    // Sinh viên 6: Trung bình yếu
    strcpy(students[5].name, "Vu Thi F");
    students[5].grades[0] = 5.8; students[5].credits[0] = 3;
    students[5].grades[1] = 5.5; students[5].credits[1] = 4;
    students[5].grades[2] = 6.0; students[5].credits[2] = 3;
    students[5].grades[3] = 5.2; students[5].credits[3] = 2;
    students[5].numSubjects = 4;
    
    // Sinh viên 7: Yếu
    strcpy(students[6].name, "Dao Van G");
    students[6].grades[0] = 5.2; students[6].credits[0] = 3;
    students[6].grades[1] = 5.0; students[6].credits[1] = 4;
    students[6].grades[2] = 5.5; students[6].credits[2] = 3;
    students[6].grades[3] = 4.8; students[6].credits[3] = 2;
    students[6].numSubjects = 4;
    
    // Sinh viên 8: Kém
    strcpy(students[7].name, "Bui Thi H");
    students[7].grades[0] = 4.5; students[7].credits[0] = 3;
    students[7].grades[1] = 4.0; students[7].credits[1] = 4;
    students[7].grades[2] = 4.2; students[7].credits[2] = 3;
    students[7].grades[3] = 3.8; students[7].credits[3] = 2;
    students[7].numSubjects = 4;
    
    // Sinh viên 9: Điểm không đều (có môn cao, có môn thấp)
    strcpy(students[8].name, "Dang Van I");
    students[8].grades[0] = 9.5; students[8].credits[0] = 3;
    students[8].grades[1] = 5.5; students[8].credits[1] = 4;
    students[8].grades[2] = 8.0; students[8].credits[2] = 3;
    students[8].grades[3] = 6.0; students[8].credits[3] = 2;
    students[8].numSubjects = 4;
    
    // Sinh viên 10: Nhiều môn học
    strcpy(students[9].name, "Nguyen Thi K");
    students[9].grades[0] = 8.0; students[9].credits[0] = 3;
    students[9].grades[1] = 7.5; students[9].credits[1] = 4;
    students[9].grades[2] = 8.5; students[9].credits[2] = 3;
    students[9].grades[3] = 7.0; students[9].credits[3] = 2;
    students[9].grades[4] = 8.2; students[9].credits[4] = 3;
    students[9].grades[5] = 7.8; students[9].credits[5] = 2;
    students[9].numSubjects = 6;
    
    // Chạy test case cho từng sinh viên
    for (int i = 0; i < 10; i++) {
        printStudentGPA(students[i], i + 1);
    }
    
    // Thống kê tổng quan
    printf("\n========================================\n");
    printf("  THỐNG KÊ TỔNG QUAN\n");
    printf("========================================\n");
    
    float totalGPA = 0.0;
    float maxGPA = 0.0;
    float minGPA = 4.0;
    char bestStudent[50] = "";
    char worstStudent[50] = "";
    
    for (int i = 0; i < 10; i++) {
        float gpa = calculateGPAByLetter(students[i].grades, students[i].credits, students[i].numSubjects);
        totalGPA += gpa;
        
        if (gpa > maxGPA) {
            maxGPA = gpa;
            strcpy(bestStudent, students[i].name);
        }
        
        if (gpa < minGPA) {
            minGPA = gpa;
            strcpy(worstStudent, students[i].name);
        }
    }
    
    printf("GPA trung bình của lớp: %.2f/4.0\n", totalGPA / 10.0);
    printf("Sinh viên có GPA cao nhất: %s (%.2f/4.0)\n", bestStudent, maxGPA);
    printf("Sinh viên có GPA thấp nhất: %s (%.2f/4.0)\n", worstStudent, minGPA);
    
    // Test case biên
    printf("\n========================================\n");
    printf("  TEST CASE BIÊN\n");
    printf("========================================\n");
    
    // Test case: Điểm 10.0 (tối đa)
    printf("\n--- Test case 1: Điểm tối đa (10.0) ---\n");
    float maxGrades[] = {10.0, 10.0, 10.0};
    int maxCredits[] = {3, 4, 3};
    float gpaMax = calculateGPAByLetter(maxGrades, maxCredits, 3);
    printf("Điểm: 10.0, 10.0, 10.0 | GPA: %.2f/4.0\n", gpaMax);
    
    // Test case: Điểm 0.0 (tối thiểu)
    printf("\n--- Test case 2: Điểm tối thiểu (0.0) ---\n");
    float minGrades[] = {0.0, 0.0, 0.0};
    int minCredits[] = {3, 4, 3};
    float gpaMin = calculateGPAByLetter(minGrades, minCredits, 3);
    printf("Điểm: 0.0, 0.0, 0.0 | GPA: %.2f/4.0\n", gpaMin);
    
    // Test case: Một môn học
    printf("\n--- Test case 3: Chỉ có một môn học ---\n");
    float singleGrade[] = {8.5};
    int singleCredit[] = {4};
    float gpaSingle = calculateGPAByLetter(singleGrade, singleCredit, 1);
    printf("Điểm: 8.5 | Tín chỉ: 4 | GPA: %.2f/4.0\n", gpaSingle);
    
    // Test case: Tín chỉ khác nhau
    printf("\n--- Test case 4: Tín chỉ khác nhau ---\n");
    float diffGrades[] = {9.0, 6.0};
    int diffCredits[] = {1, 4};  // Môn điểm thấp có nhiều tín chỉ hơn
    float gpaDiff = calculateGPAByLetter(diffGrades, diffCredits, 2);
    printf("Điểm: 9.0 (1 TC), 6.0 (4 TC) | GPA: %.2f/4.0\n", gpaDiff);
    printf("(Môn có nhiều tín chỉ ảnh hưởng nhiều hơn đến GPA)\n");
    
    return 0;
}
