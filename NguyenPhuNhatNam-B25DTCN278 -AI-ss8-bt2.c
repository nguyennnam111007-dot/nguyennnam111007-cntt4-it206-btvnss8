#include <stdio.h>
#include <string.h>

/* Định nghĩa struct Student */
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;
    int id;
    char name[50];
    int age;
    float gpa;
};

/* Hàm in header của bảng */
void printHeader(void) {
    printf("+------+----------------------+------+------+\n");
    printf("|  ID  |        Name          | Age  | GPA  |\n");
    printf("+------+----------------------+------+------+\n");
    
}

/* Hàm in một dòng dữ liệu sinh viên */
void printStudent(struct Student *s) {
    printf("| %4d | %-20s | %4d | %4.2f |\n", 
        s->id, s->name, s->age, s->gpa);
}

/* Hàm in footer của bảng */
void printFooter(void) {
    printf("+------+----------------------+------+------+\n");  
}

/* Loại bỏ ký tự newline trong bộ đệm */
void removeN(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

/* Sửa hàm để nhận đúng số lượng sinh viên (dùng tham số n) */
void addStudent(struct Student *s, int n) {
    for(int i = 0; i < n; i++) {
        printf("Nhap sinh vien thu %d:\n", i + 1);
        printf("Nhap ID: ");
        scanf("%d", &s[i].id);
        removeN();
        printf("Nhap Name: ");
        fgets(s[i].name, sizeof(s[i].name), stdin);
        // Loại bỏ ký tự newline ở cuối tên nếu có
        size_t len = strlen(s[i].name);
        if (len > 0 && s[i].name[len - 1] == '\n') {
            s[i].name[len - 1] = '\0';
        }
        printf("Nhap Age: ");
        scanf("%d", &s[i].age);
        removeN();
        printf("Nhap GPA: ");
        scanf("%f", &s[i].gpa);
        removeN();
    }
}

int main(void) {
    /* Khởi tạo 3 sinh viên */
    struct Student students[3];
    int n = 3;
    addStudent(students, n);

    /* In tiêu đề chương trình */
    printf("=== DANH SACH SINH VIEN ===\n\n");

    /* In bảng danh sách sinh viên */
    printHeader();
    
    for (int i = 0; i < n; i++) {
        printStudent(&students[i]);
    }
    
    printFooter();

    return 0;
}
