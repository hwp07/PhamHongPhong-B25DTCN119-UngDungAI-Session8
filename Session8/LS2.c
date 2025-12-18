#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm lưu danh sách sinh viên vào file
void saveToFile(struct Student students[], int n, const char* filename) {
    FILE *file = fopen(filename, "w");
    
    if (file == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return;
    }
    
    // Ghi tiêu đề bảng vào file
    fprintf(file, "\n");
    fprintf(file, "+----+------------------+------+-------+\n");
    fprintf(file, "| ID |      Name        | Age  |  GPA  |\n");
    fprintf(file, "+----+------------------+------+-------+\n");
    
    // Ghi thông tin từng sinh viên vào file
    for (int i = 0; i < n; i++) {
        fprintf(file, "| %-2d | %-16s | %-4d | %5.2f |\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    // Ghi dòng kết thúc bảng vào file
    fprintf(file, "+----+------------------+------+-------+\n");
    fprintf(file, "\n");
    
    fclose(file);
    printf("Da luu danh sach sinh vien vao file %s thanh cong!\n", filename);
}

int main() {
    struct Student students[5];
    int n; // Số lượng sinh viên muốn nhập
    
    // Nhập số lượng sinh viên
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    
    // Kiểm tra số lượng hợp lệ
    if (n < 1 || n > 5) {
        printf("So luong khong hop le! Chi cho phep tu 1 den 5 sinh vien.\n");
        return 1;
    }
    
    // Nhập thông tin từng sinh viên
    printf("\n=== NHAP THONG TIN SINH VIEN ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);
        
        // ID tự động tăng
        students[i].id = i + 1;
        
        // Nhập tên
        printf("Nhap ten: ");
        getchar(); // Xóa ký tự '\n' còn lại trong buffer
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xóa ký tự '\n' ở cuối chuỗi nếu có
        int len = strlen(students[i].name);
        if (len > 0 && students[i].name[len - 1] == '\n') {
            students[i].name[len - 1] = '\0';
        }
        
        // Nhập tuổi
        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);
        
        // Nhập GPA
        printf("Nhap GPA: ");
        scanf("%f", &students[i].gpa);
    }
    
    // Lưu danh sách sinh viên vào file
    saveToFile(students, n, "students.txt");
    
    return 0;
}

