#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    float gpa;
};

/**
 * Hàm tính GPA trung bình của một danh sách sinh viên
 * @param students Mảng các sinh viên
 * @param n Số lượng sinh viên trong danh sách
 * @return GPA trung bình của lớp, trả về -1.0 nếu danh sách rỗng
 */
float calculateAverageGPA(struct Student students[], int n) {
    if (n <= 0) {
        printf("Loi: Danh sach sinh vien rong! Khong the tinh GPA trung binh.\n");
        return -1.0; // Giá trị đặc biệt để đánh dấu lỗi
    }
    
    float sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    
    return sum / n;
}

int main() {
    // Tạo danh sách giả lập gồm 10 sinh viên
    struct Student students[10] = {
        {1, "Nguyen Van An", 3.50},
        {2, "Tran Thi Binh", 3.75},
        {3, "Le Van Cuong", 3.20},
        {4, "Pham Thi Dung", 3.90},
        {5, "Hoang Van Em", 3.45},
        {6, "Vu Thi Phuong", 3.85},
        {7, "Dao Van Giang", 3.30},
        {8, "Bui Thi Hoa", 3.95},
        {9, "Dang Van Kien", 3.55},
        {10, "Nguyen Thi Lan", 3.70}
    };
    
    // Test case 1: Tính GPA trung bình với danh sách có 10 sinh viên
    printf("=== Test case 1: Danh sach co 10 sinh vien ===\n");
    float averageGPA = calculateAverageGPA(students, 10);
    if (averageGPA >= 0) {
        printf("GPA trung binh cua lop la: %.2f\n", averageGPA);
    }
    printf("\n");
    
    // Test case 2: Kiểm tra trường hợp danh sách rỗng (n = 0)
    printf("=== Test case 2: Danh sach rong (n = 0) ===\n");
    struct Student emptyList[10];
    float emptyGPA = calculateAverageGPA(emptyList, 0);
    if (emptyGPA < 0) {
        printf("Chuong trinh van tiep tuc chay, khong bi dung do loi chia cho 0.\n");
    }
    printf("\n");
    
    // Test case 3: Kiểm tra trường hợp n < 0 (trường hợp không hợp lệ)
    printf("=== Test case 3: Danh sach khong hop le (n < 0) ===\n");
    float invalidGPA = calculateAverageGPA(students, -1);
    if (invalidGPA < 0) {
        printf("Chuong trinh van tiep tuc chay, khong bi dung do loi chia cho 0.\n");
    }
    
    return 0;
}

