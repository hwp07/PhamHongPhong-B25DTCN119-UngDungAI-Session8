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
            strstr(line, "| ID |") != NULL || 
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
                int len = strlen(name);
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

// Hàm in danh sách sinh viên ra màn hình dưới dạng bảng
void printTable(struct Student students[], int n) {
    if (n == 0) {
        printf("Danh sach sinh vien rong!\n");
        return;
    }
    
    // In tiêu đề bảng
    printf("\n");
    printf("+----+------------------+------+-------+\n");
    printf("| ID |      Name        | Age  |  GPA  |\n");
    printf("+----+------------------+------+-------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %-2d | %-16s | %-4d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+----+------------------+------+-------+\n");
    printf("\n");
}

int main() {
    struct Student students[100]; // Mảng để lưu sinh viên
    int count;
    
    // Đọc dữ liệu từ file
    count = readFromFile(students, 100, "students.txt");
    
    if (count > 0) {
        printf("Da doc thanh cong %d sinh vien tu file students.txt\n", count);
        
        // In danh sách sinh viên ra màn hình
        printTable(students, count);
    } else {
        printf("Khong doc duoc du lieu tu file hoac file rong!\n");
    }
    
    return 0;
}

