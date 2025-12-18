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

    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        lineNumber++;

        // Bỏ qua dòng trống, dòng tiêu đề và dòng phân cách
        if (line[0] == '\n' || line[0] == '+' ||
            strstr(line, "| ID |") != NULL) {
            continue;
        }

        // Kiểm tra nếu là dòng dữ liệu (bắt đầu bằng "|")
        if (line[0] == '|' && lineNumber > 3) {
            int id, age;
            char name[50];
            float gpa;

            if (sscanf(line, "| %d | %49[^|] | %d | %f |",
                       &id, name, &age, &gpa) == 4) {
                // Cắt khoảng trắng dư ở cuối tên
                int len = (int)strlen(name);
                while (len > 0 && name[len - 1] == ' ') {
                    name[len - 1] = '\0';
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

    printf("\n");
    printf("+----+------------------+------+-------+\n");
    printf("| ID |      Name        | Age  |  GPA  |\n");
    printf("+----+------------------+------+-------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %-2d | %-16s | %-4d | %5.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+----+------------------+------+-------+\n");
    printf("\n");
}

// Hàm sắp xếp theo GPA giảm dần (selection sort)
void sortByGPA(struct Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        // Giả sử phần tử lớn nhất hiện tại ở vị trí i
        int maxIndex = i;

        // Tìm phần tử có GPA lớn nhất trong đoạn [i+1, n-1]
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[maxIndex].gpa) {
                maxIndex = j;
            }
        }

        // Đổi chỗ sinh viên có GPA lớn nhất về vị trí i
        if (maxIndex != i) {
            struct Student temp = students[i];
            students[i] = students[maxIndex];
            students[maxIndex] = temp;
        }
    }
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

    printf("Danh sach ban dau (theo thu tu trong file):\n");
    printTable(students, count);

    // Sắp xếp theo GPA giảm dần
    sortByGPA(students, count);

    printf("Danh sach sau khi sap xep theo GPA giam dan:\n");
    printTable(students, count);

    return 0;
}


