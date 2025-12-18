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

}

int main() {
    // Khởi tạo 3 sinh viên
    struct Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2}
    };
    
    // In tiêu đề bảng
    printf("\n");
    printf("+----+------------------+------+-------+\n");
    printf("| ID |      Name        | Age  |  GPA  |\n");
    printf("+----+------------------+------+-------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < 3; i++) {
        printf("| %-2d | %-16s | %-4d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+----+------------------+------+-------+\n");
    printf("\n");
    
    // Lưu danh sách sinh viên vào file
    saveToFile(students, 3, "students.txt");
    
    return 0;
}

