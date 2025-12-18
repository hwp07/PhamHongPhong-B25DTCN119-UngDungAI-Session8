#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm đọc dữ liệu từ file và lưu vào mảng Student
// (tái sử dụng logic của LS4.c để đảm bảo đọc đúng định dạng bảng)
int readFromFile(struct Student students[], int maxSize, const char* filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }
    
    char line[200];
    int count = 0;
    int lineNumber = 0;
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        lineNumber++;
        
        // Bỏ qua dòng trống, dòng tiêu đề và dòng phân cách
        if (line[0] == '\n' || line[0] == '+' || 
            strstr(line, "| ID |") != NULL) {
            continue;
        }
        
        // Kiểm tra nếu là dòng dữ liệu (bắt đầu bằng "|")
        if (line[0] == '|' && lineNumber > 3) {
            // Parse dữ liệu từ dòng: | ID | Name | Age | GPA |
            int id, age;
            char name[50];
            float gpa;
            
            if (sscanf(line, "| %d | %49[^|] | %d | %f |", &id, name, &age, &gpa) == 4) {
                // Loại bỏ khoảng trắng thừa ở đầu và cuối tên
                int len = (int)strlen(name);
                while (len > 0 && name[len-1] == ' ') {
                    name[len-1] = '\0';
                    len--;
                }
                while (name[0] == ' ') {
                    memmove(name, name + 1, strlen(name));
                }
                
                students[count].id = id;
                strcpy(students[count].name, name);
                students[count].age = age;
                students[count].gpa = gpa;
                count++;
            }
        }
    }
    
    fclose(file);
    return count;
}

/**
 * Hàm tìm kiếm sinh viên theo ID trong danh sách.
 * - Nếu ID hợp lệ (> 0) và tồn tại trong danh sách: in thông tin sinh viên.
 * - Nếu ID là số âm, bằng 0, là ký tự chữ, hoặc không tồn tại trong danh sách:
 *   in thông báo lỗi và kết thúc chương trình.
 *
 * @param students Mảng các sinh viên đã đọc từ file.
 * @param n        Số lượng sinh viên trong mảng.
 * @param input    Chuỗi ID nhập vào từ bàn phím (dạng string để kiểm tra ký tự).
 */
void findStudentById(struct Student students[], int n, const char *input) {
    // Kiểm tra chuỗi nhập vào có phải toàn là chữ số hay không
    int i = 0;
    if (input[0] == '\0' || input[0] == '\n') {
        printf("Loi: ID khong hop le!\n");
        exit(1);
    }
    
    // Cho phép ký tự xuống dòng ở cuối, bỏ qua nó
    // và kiểm tra từng ký tự còn lại phải là chữ số
    int hasDigit = 0;
    while (input[i] != '\0' && input[i] != '\n') {
        if (input[i] < '0' || input[i] > '9') {
            printf("Loi: ID phai la so duong!\n");
            exit(1);
        }
        hasDigit = 1;
        i++;
    }
    
    if (!hasDigit) {
        printf("Loi: ID khong hop le!\n");
        exit(1);
    }
    
    // Chuyển chuỗi sang số nguyên
    int id = atoi(input);
    
    // Kiểm tra ID có phải là số dương
    if (id <= 0) {
        printf("Loi: ID phai la so duong!\n");
        exit(1);
    }
    
    // Tìm kiếm trong danh sách
    for (int j = 0; j < n; j++) {
        if (students[j].id == id) {
            // In thông tin sinh viên theo đúng format bảng
            printf("\nThong tin sinh vien co ID = %d:\n", id);
            printf("+----+------------------+------+-------+\n");
            printf("| ID |      Name        | Age  |  GPA  |\n");
            printf("+----+------------------+------+-------+\n");
            printf("| %-2d | %-16s | %-4d | %5.2f |\n",
                   students[j].id,
                   students[j].name,
                   students[j].age,
                   students[j].gpa);
            printf("+----+------------------+------+-------+\n");
            return;
        }
    }
    
    // Không tìm thấy sinh viên
    printf("Loi: Khong tim thay sinh vien co ID = %d trong danh sach!\n", id);
    exit(1);
}

int main() {
    struct Student students[100];
    int count;
    
    // Đọc dữ liệu từ file
    count = readFromFile(students, 100, "students.txt");
    
    if (count <= 0) {
        printf("Khong doc duoc du lieu tu file hoac file rong!\n");
        return 1;
    }
    
    char input[50];
    
    printf("Nhap ID sinh vien can tim: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Loi: Khong doc duoc ID!\n");
        return 1;
    }
    
    // Gọi hàm tìm kiếm
    findStudentById(students, count, input);
    
    return 0;
}


