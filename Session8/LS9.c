/**
 * @file LS9.c
 * @brief Cài đặt các hàm quản lý danh sách sinh viên bằng mảng tĩnh.
 */

#include <stdio.h>
#include <string.h>

/// Số lượng sinh viên tối đa trong danh sách (có thể thay đổi tùy bài).
#define MAX_STUDENTS 100

/**
 * @brief Cấu trúc lưu thông tin một sinh viên.
 */
typedef struct {
    int id;             ///< Mã số sinh viên (duy nhất).
    char name[50];      ///< Họ tên sinh viên.
    int age;            ///< Tuổi.
    float gpa;          ///< Điểm trung bình (GPA).
} Student;

/**
 * @brief Thêm một sinh viên mới vào danh sách.
 *
 * Hàm sẽ kiểm tra các điều kiện sau trước khi thêm:
 * - Danh sách đã đầy (vượt quá @p capacity ) hay chưa.
 * - ID của sinh viên mới (@p newStudent.id ) đã tồn tại trong danh sách hay chưa.
 *
 * Nếu xảy ra một trong các lỗi trên, hàm KHÔNG thêm sinh viên vào danh sách
 * và in thông báo lỗi ra màn hình.
 *
 * @param list      Mảng sinh viên đang được sử dụng làm danh sách.
 *                  Mảng này phải có kích thước tối thiểu là @p capacity phần tử.
 * @param size      Con trỏ tới biến lưu số lượng sinh viên hiện có trong danh sách.
 *                  Giá trị *@p size sẽ được tăng lên 1 nếu thêm thành công.
 * @param capacity  Số lượng phần tử tối đa mà mảng @p list có thể chứa
 *                  (ví dụ: `MAX_STUDENTS`).
 * @param newStudent Cấu trúc sinh viên chứa đầy đủ thông tin cần thêm vào danh sách.
 *
 * @return int
 * - 1 nếu thêm sinh viên thành công.
 * - 0 nếu không thêm được (do trùng ID hoặc danh sách đã đầy).
 */
int addStudent(Student list[], int *size, int capacity, Student newStudent) {
    int i;

    /* Kiểm tra danh sách đã đầy chưa */
    if (*size >= capacity) {
        printf("Loi: Danh sach sinh vien da day, khong the them moi.\n");
        return 0; /* Thêm thất bại */
    }

    /* Kiểm tra trùng ID */
    for (i = 0; i < *size; i++) {
        if (list[i].id == newStudent.id) {
            printf("Loi: ID %d da ton tai, khong the them sinh vien moi.\n", newStudent.id);
            return 0; /* Thêm thất bại do trùng ID */
        }
    }

    /* Thêm sinh viên vào cuối danh sách */
    list[*size] = newStudent;
    (*size)++;

    return 1; /* Thêm thành công */
}

/**
 * @brief Xóa một sinh viên khỏi danh sách theo ID.
 *
 * Hàm sẽ tìm sinh viên có ID bằng @p id trong mảng @p list.
 * Nếu tìm thấy:
 * - Phần tử đó sẽ bị xóa bằng cách dịch các phần tử phía sau lên trước một vị trí.
 * - Giá trị *@p size sẽ giảm đi 1.
 *
 * Nếu không tìm thấy ID phù hợp, hàm sẽ in thông báo lỗi và không thay đổi danh sách.
 *
 * @param list  Mảng sinh viên đang được sử dụng làm danh sách.
 * @param size  Con trỏ tới biến lưu số lượng sinh viên hiện có trong danh sách.
 *              Giá trị *@p size có thể bị giảm đi 1 nếu xóa thành công.
 * @param id    Mã số sinh viên cần xóa khỏi danh sách.
 *
 * @return int
 * - 1 nếu xóa sinh viên thành công.
 * - 0 nếu không tìm thấy sinh viên có ID tương ứng.
 */
int deleteStudent(Student list[], int *size, int id) {
    int i, j;

    /* Tìm vị trí sinh viên có ID cần xóa */
    int index = -1;
    for (i = 0; i < *size; i++) {
        if (list[i].id == id) {
            index = i;
            break;
        }
    }

    /* Nếu không tìm thấy, báo lỗi */
    if (index == -1) {
        printf("Loi: Khong tim thay sinh vien co ID %d trong danh sach.\n", id);
        return 0; /* Xóa thất bại */
    }

    /* Dịch các phần tử phía sau lên trước để "che" phần tử bị xóa */
    for (j = index; j < *size - 1; j++) {
        list[j] = list[j + 1];
    }

    (*size)--; /* Giảm số lượng sinh viên */

    return 1; /* Xóa thành công */
}

/* Hàm main: chạy các test case theo yêu cầu đề bài */
int main(void) {
    Student list[MAX_STUDENTS];
    int size = 0;

    /* 1. Thêm 3 sinh viên mẫu */
    Student s1 = {1, "An",   20, 7.5f};
    Student s2 = {2, "Binh", 21, 8.0f};
    Student s3 = {3, "Cuong",19, 6.8f};

    printf("=== Them 3 sinh vien mau ===\n");
    addStudent(list, &size, MAX_STUDENTS, s1);
    addStudent(list, &size, MAX_STUDENTS, s2);
    addStudent(list, &size, MAX_STUDENTS, s3);

    /* 2. Thu them 1 sinh vien co ID bi trung */
    Student s_dup = {2, "Trung ID", 22, 7.0f}; /* ID=2 da ton tai */
    printf("\n=== Thu them sinh vien co ID bi trung ===\n");
    addStudent(list, &size, MAX_STUDENTS, s_dup);

    /* 3. Thu xoa 1 sinh vien co ID khong ton tai */
    printf("\n=== Thu xoa sinh vien co ID khong ton tai (ID = 999) ===\n");
    deleteStudent(list, &size, 999);

    /* 4. Thuc hien I/O giong test: them SV (4, Dung, 22, 6.5) va xoa SV co ID = 2 */
    Student s4 = {4, "Dung", 22, 6.5f};
    printf("\n=== Them sinh vien (4, Dung, 22, 6.5) ===\n");
    addStudent(list, &size, MAX_STUDENTS, s4);

    printf("\n=== Xoa sinh vien co ID = 2 ===\n");
    deleteStudent(list, &size, 2);

    /* 5. In danh sach sinh vien con lai */
    printf("\n=== Danh sach sinh vien sau cac thao tac ===\n");
    printf("%-5s %-15s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    for (int i = 0; i < size; i++) {
        printf("%-5d %-15s %-5d %-5.2f\n",
               list[i].id,
               list[i].name,
               list[i].age,
               list[i].gpa);
    }

    return 0;
}

