// Chương trình LS10: Menu quản lý sinh viên
// Yêu cầu:
//  - Sử dụng vòng lặp do...while và cấu trúc switch...case cho menu.
//  - struct SinhVien chỉ gồm: ID, Tên, Điểm.
//  - Mã nguồn có comment chi tiết, dễ hiểu, tuân thủ chuẩn C hiện đại.

#include <stdio.h>   // Thư viện chuẩn cho nhập/xuất (printf, scanf, fopen, ...)
#include <string.h>  // Thư viện xử lý chuỗi (strlen, strchr, ...)

// Hằng số quy định số sinh viên tối đa trong danh sách
#define MAX_STUDENTS 100

// Cấu trúc lưu thông tin một sinh viên
typedef struct {
    int id;           // Mã số sinh viên (duy nhất)
    char name[50];    // Họ tên sinh viên
    float score;      // Điểm (ví dụ: điểm trung bình, thang 10)
} Student;

// ===== Prototype các hàm tiện ích =====
void clearInputBuffer(void);
void removeNewline(char *str);

// ===== Prototype hàm khởi tạo dữ liệu mẫu =====
void khoiTaoDuLieuMau(Student list[], int *size);

// ===== Prototype các hàm chức năng chính =====
void nhapSinhVien(Student list[], int *size);
void inDanhSach(const Student list[], int size);
void ghiFile(const char *filename, const Student list[], int size);
void docFile(const char *filename, Student list[], int *size);
void timKiem(const Student list[], int size);
void sapXep(Student list[], int size);
void themSinhVien(Student list[], int *size);
void xoaSinhVien(Student list[], int *size);

// ===== Hàm hiển thị menu =====
void hienThiMenu() {
    printf("\n===== MENU QUAN LY SINH VIEN =====\n");
    printf("1. Nhap sinh vien\n");
    printf("2. In danh sach\n");
    printf("3. Ghi file\n");
    printf("4. Doc file\n");
    printf("5. Tim kiem\n");
    printf("6. Sap xep\n");
    printf("7. Them sinh vien\n");
    printf("8. Xoa sinh vien\n");
    printf("0. Thoat chuong trinh\n");
    printf("==================================\n");
    printf("Nhap lua chon cua ban: ");
}

int main(void) {
    Student list[MAX_STUDENTS]; // Mảng lưu danh sách sinh viên
    int size = 0;               // Số lượng sinh viên hiện có trong danh sách
    int choice = -1;            // Biến lưu lựa chọn menu của người dùng

    // Khởi tạo dữ liệu mẫu để có sẵn danh sách 10 sinh viên dùng để test
    // (có thể comment dòng sau nếu không muốn tự động thêm dữ liệu)
    khoiTaoDuLieuMau(list, &size);

    // Vòng lặp do...while để menu lặp lại liên tục cho tới khi người dùng chọn 0
    do {
        hienThiMenu();

        // Đọc lựa chọn từ bàn phím và kiểm tra kết quả trả về của scanf
        if (scanf("%d", &choice) != 1) {
            // Nếu scanf không đọc được số nguyên, in thông báo lỗi và xóa bộ đệm
            printf("Nhap khong hop le. Vui long nhap mot so nguyen.\n");
            clearInputBuffer();
            continue; // Quay lại đầu vòng lặp để hiển thị menu lại
        }

        // Xóa bỏ phần còn lại trên dòng (nếu người dùng nhập thêm kí tự)
        clearInputBuffer();

        switch (choice) {
            case 1:
                // Nhập lại toàn bộ danh sách sinh viên (ghi đè danh sách cũ)
                nhapSinhVien(list, &size);
                break;

            case 2:
                // In danh sách sinh viên hiện tại ra màn hình
                inDanhSach(list, size);
                break;

            case 3:
                // Ghi danh sách sinh viên ra file văn bản
                ghiFile("students_menu.txt", list, size);
                break;

            case 4:
                // Đọc danh sách sinh viên từ file văn bản
                docFile("students_menu.txt", list, &size);
                break;

            case 5:
                // Tìm kiếm sinh viên trong danh sách
                timKiem(list, size);
                break;

            case 6:
                // Sắp xếp danh sách sinh viên theo điểm giảm dần
                sapXep(list, size);
                break;

            case 7:
                // Thêm một sinh viên mới vào cuối danh sách
                themSinhVien(list, &size);
                break;

            case 8:
                // Xóa sinh viên khỏi danh sách theo ID
                xoaSinhVien(list, &size);
                break;

            case 0:
                printf("Dang thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le. Vui long nhap lai.\n");
                break;
        }

    } while (choice != 0); // Điều kiện dừng: người dùng chọn 0

    return 0;
}

// ============================================================================
//                    CÀI ĐẶT CÁC HÀM TIỆN ÍCH
// ============================================================================

/**
 * @brief Xóa bỏ toàn bộ ký tự còn lại trên dòng nhập hiện tại.
 *
 * Hàm này dùng sau khi gọi scanf để loại bỏ phần dư (ví dụ người dùng gõ
 * "1abc" thì 'abc' sẽ bị bỏ đi), giúp các lần nhập sau không bị sai.
 */
void clearInputBuffer(void) {
    int c;
    // Đọc liên tục cho tới khi gặp ký tự xuống dòng '\n' hoặc EOF
    while ((c = getchar()) != '\n' && c != EOF) {
        // không làm gì, chỉ bỏ qua
    }
}

/**
 * @brief Loại bỏ ký tự xuống dòng '\n' ở cuối chuỗi (nếu có).
 *
 * Hàm này thường dùng sau khi đọc chuỗi bằng fgets.
 */
void removeNewline(char *str) {
    if (str == NULL) {
        return;
    }

    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0'; // thay '\n' bằng ký tự kết thúc chuỗi
    }
}

// ============================================================================
//                  HÀM KHỞI TẠO DỮ LIỆU MẪU (MOCK DATA)
// ============================================================================

/**
 * @brief Khởi tạo sẵn 10 sinh viên mẫu trong danh sách.
 *
 * Hàm này sẽ:
 *  - Gán sẵn 10 bản ghi sinh viên với ID, tên, điểm cố định.
 *  - Ghi đè danh sách hiện tại (nếu có) bằng dữ liệu mẫu.
 *  - Cập nhật lại biến size tương ứng.
 *
 * Mục đích: giúp test nhanh các chức năng In danh sách, Sắp xếp,...
 * mà không cần nhập tay từng sinh viên.
 */
void khoiTaoDuLieuMau(Student list[], int *size) {
    // Định nghĩa một mảng tạm 10 sinh viên với dữ liệu ví dụ
    Student mock[] = {
        {1,  "Nguyen Van A",  8.5f},
        {2,  "Tran Thi B",    7.8f},
        {3,  "Le Van C",      9.0f},
        {4,  "Pham Thi D",    6.5f},
        {5,  "Hoang Van E",   8.0f},
        {6,  "Do Thi F",      5.5f},
        {7,  "Phan Van G",    9.5f},
        {8,  "Vu Thi H",      7.0f},
        {9,  "Dang Van I",    6.8f},
        {10, "Bui Thi K",     8.2f}
    };

    int nMock = (int)(sizeof(mock) / sizeof(mock[0]));

    // Đảm bảo không vượt quá MAX_STUDENTS (trong trường hợp bạn đổi hằng số)
    if (nMock > MAX_STUDENTS) {
        nMock = MAX_STUDENTS;
    }

    // Sao chép dữ liệu mẫu vào danh sách chính
    for (int i = 0; i < nMock; i++) {
        list[i] = mock[i];
    }

    *size = nMock; // Cập nhật lại kích thước danh sách

    printf("Da khoi tao %d sinh vien mau trong danh sach.\n", *size);
}

// ============================================================================
//                    CÀI ĐẶT CÁC HÀM CHỨC NĂNG CHÍNH
// ============================================================================

/**
 * @brief Nhập lại toàn bộ danh sách sinh viên.
 *
 * Hàm sẽ hỏi số lượng sinh viên cần nhập, sau đó nhập lần lượt
 * thông tin cho từng sinh viên: ID, Tên, Điểm.
 * Danh sách cũ sẽ bị ghi đè bằng danh sách mới.
 */
void nhapSinhVien(Student list[], int *size) {
    int n;

    printf("Nhap so luong sinh vien (toi da %d): ", MAX_STUDENTS);
    if (scanf("%d", &n) != 1) {
        printf("Nhap khong hop le. Huy thao tac nhap.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (n < 0 || n > MAX_STUDENTS) {
        printf("So luong sinh vien khong hop le.\n");
        return;
    }

    // Nhập thông tin cho từng sinh viên
    for (int i = 0; i < n; i++) {
        Student s;

        printf("\n--- Sinh vien thu %d ---\n", i + 1);

        // Nhập ID
        printf("Nhap ID: ");
        if (scanf("%d", &s.id) != 1) {
            printf("ID khong hop le. Huy thao tac.\n");
            clearInputBuffer();
            return;
        }
        clearInputBuffer();

        // Nhập tên (có thể có khoảng trắng nên dùng fgets)
        printf("Nhap ten: ");
        if (fgets(s.name, sizeof(s.name), stdin) == NULL) {
            printf("Loi khi nhap ten. Huy thao tac.\n");
            return;
        }
        removeNewline(s.name);

        // Nhập điểm
        printf("Nhap diem: ");
        if (scanf("%f", &s.score) != 1) {
            printf("Diem khong hop le. Huy thao tac.\n");
            clearInputBuffer();
            return;
        }
        clearInputBuffer();

        list[i] = s; // Gán cấu trúc tạm vào mảng
    }

    *size = n; // Cập nhật lại số lượng sinh viên trong danh sách
    printf("Da nhap xong %d sinh vien.\n", *size);
}

/**
 * @brief In danh sách sinh viên ra màn hình dưới dạng bảng.
 */
void inDanhSach(const Student list[], int size) {
    if (size <= 0) {
        printf("Danh sach rong, khong co sinh vien de in.\n");
        return;
    }

    printf("\n===== DANH SACH SINH VIEN =====\n");
    printf("%-10s %-30s %-10s\n", "ID", "Ten", "Diem");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < size; i++) {
        printf("%-10d %-30s %-10.2f\n",
               list[i].id,
               list[i].name,
               list[i].score);
    }
}

/**
 * @brief Ghi danh sách sinh viên ra file văn bản.
 *
 * Định dạng file (mỗi sinh viên trên một dòng):
 *   ID;Tên;Điểm
 *
 * Ví dụ:
 *   1;Nguyen Van A;8.50
 */
void ghiFile(const char *filename, const Student list[], int size) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Khong the mo file '%s' de ghi.\n", filename);
        return;
    }

    // Ghi số lượng sinh viên ở dòng đầu (giúp đọc lại dễ hơn)
    fprintf(fp, "%d\n", size);

    // Ghi lần lượt từng sinh viên
    for (int i = 0; i < size; i++) {
        fprintf(fp, "%d;%s;%.2f\n", list[i].id, list[i].name, list[i].score);
    }

    fclose(fp);
    printf("Da ghi %d sinh vien ra file '%s'.\n", size, filename);
}

/**
 * @brief Đọc danh sách sinh viên từ file văn bản.
 *
 * Định dạng phải giống với hàm ghiFile:
 *   Dòng 1: số lượng sinh viên (nguyên dương hoặc 0)
 *   Các dòng tiếp theo: ID;Tên;Điểm
 */
void docFile(const char *filename, Student list[], int *size) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Khong the mo file '%s' de doc.\n", filename);
        return;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1) {
        printf("File khong dung dinh dang (khong doc duoc so luong sinh vien).\n");
        fclose(fp);
        return;
    }

    if (n < 0 || n > MAX_STUDENTS) {
        printf("So luong sinh vien trong file khong hop le.\n");
        fclose(fp);
        return;
    }

    // Đọc ký tự newline còn lại sau số lượng
    int c;
    while ((c = fgetc(fp)) != '\n' && c != EOF) {
        // bỏ qua
    }

    int count = 0;
    char line[256];

    while (count < n && fgets(line, sizeof(line), fp) != NULL) {
        Student s;

        // Xóa ký tự xuống dòng ở cuối (nếu có)
        removeNewline(line);

        // Tách theo dạng: ID;Tên;Điểm
        // %d đọc ID, %49[^;] đọc tối đa 49 ký tự cho tên (dừng ở ';'),
        // %f đọc điểm.
        if (sscanf(line, "%d;%49[^;];%f", &s.id, s.name, &s.score) == 3) {
            list[count] = s;
            count++;
        }
    }

    fclose(fp);
    *size = count;
    printf("Da doc %d sinh vien tu file '%s'.\n", *size, filename);
}

/**
 * @brief Tìm kiếm sinh viên trong danh sách.
 *
 * Người dùng có thể chọn:
 *  1. Tìm theo ID
 *  2. Tìm theo tên (chuỗi con, không phân biệt hoa/thường đơn giản)
 */
void timKiem(const Student list[], int size) {
    if (size <= 0) {
        printf("Danh sach rong, khong co sinh vien de tim kiem.\n");
        return;
    }

    int mode;
    printf("Chon che do tim kiem:\n");
    printf("1. Theo ID\n");
    printf("2. Theo ten (chuoi con)\n");
    printf("Nhap lua chon: ");

    if (scanf("%d", &mode) != 1) {
        printf("Nhap khong hop le.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (mode == 1) {
        int id;
        printf("Nhap ID can tim: ");
        if (scanf("%d", &id) != 1) {
            printf("ID khong hop le.\n");
            clearInputBuffer();
            return;
        }
        clearInputBuffer();

        int found = 0;
        for (int i = 0; i < size; i++) {
            if (list[i].id == id) {
                printf("Da tim thay sinh vien:\n");
                printf("ID: %d, Ten: %s, Diem: %.2f\n",
                       list[i].id, list[i].name, list[i].score);
                found = 1;
                break; // dừng sau khi tìm được
            }
        }

        if (!found) {
            printf("Khong tim thay sinh vien co ID = %d.\n", id);
        }

    } else if (mode == 2) {
        char keyword[50];
        printf("Nhap ten (hoac mot phan ten) can tim: ");
        if (fgets(keyword, sizeof(keyword), stdin) == NULL) {
            printf("Loi khi nhap chuoi tim kiem.\n");
            return;
        }
        removeNewline(keyword);

        if (keyword[0] == '\0') {
            printf("Chuoi tim kiem rong.\n");
            return;
        }

        int found = 0;
        printf("Cac sinh vien co ten chua '%s':\n", keyword);
        for (int i = 0; i < size; i++) {
            if (strstr(list[i].name, keyword) != NULL) {
                printf("ID: %d, Ten: %s, Diem: %.2f\n",
                       list[i].id, list[i].name, list[i].score);
                found = 1;
            }
        }

        if (!found) {
            printf("Khong tim thay sinh vien nao phu hop.\n");
        }

    } else {
        printf("Lua chon che do tim kiem khong hop le.\n");
    }
}

/**
 * @brief Sắp xếp danh sách sinh viên theo điểm giảm dần.
 *
 * Nếu hai sinh viên có cùng điểm, sẽ sắp xếp theo tên tăng dần (theo bảng chữ cái).
 * Thuật toán sử dụng: bubble sort đơn giản (dễ hiểu cho người mới học).
 */
void sapXep(Student list[], int size) {
    if (size <= 1) {
        printf("Danh sach co 0 hoac 1 sinh vien, khong can sap xep.\n");
        return;
    }

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            int shouldSwap = 0;

            // So sánh điểm: nếu phần tử trước có điểm nhỏ hơn thì đổi chỗ
            if (list[j].score < list[j + 1].score) {
                shouldSwap = 1;
            } else if (list[j].score == list[j + 1].score) {
                // Nếu điểm bằng nhau thì so sánh tên theo thứ tự từ điển
                if (strcmp(list[j].name, list[j + 1].name) > 0) {
                    shouldSwap = 1;
                }
            }

            if (shouldSwap) {
                Student tmp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = tmp;
            }
        }
    }

    printf("Da sap xep danh sach sinh vien theo diem giam dan.\n");
}

/**
 * @brief Thêm một sinh viên mới vào cuối danh sách.
 */
void themSinhVien(Student list[], int *size) {
    if (*size >= MAX_STUDENTS) {
        printf("Danh sach da day, khong the them sinh vien moi.\n");
        return;
    }

    Student s;

    printf("Nhap ID: ");
    if (scanf("%d", &s.id) != 1) {
        printf("ID khong hop le.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Nhap ten: ");
    if (fgets(s.name, sizeof(s.name), stdin) == NULL) {
        printf("Loi khi nhap ten.\n");
        return;
    }
    removeNewline(s.name);

    printf("Nhap diem: ");
    if (scanf("%f", &s.score) != 1) {
        printf("Diem khong hop le.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    list[*size] = s;
    (*size)++;

    printf("Da them 1 sinh vien vao danh sach. Tong so sinh vien: %d\n", *size);
}

/**
 * @brief Xóa sinh viên khỏi danh sách theo ID.
 *
 * Sau khi xóa, các phần tử phía sau sẽ được dồn lên để không tạo khoảng trống.
 */
void xoaSinhVien(Student list[], int *size) {
    if (*size <= 0) {
        printf("Danh sach rong, khong co sinh vien de xoa.\n");
        return;
    }

    int id;
    printf("Nhap ID cua sinh vien can xoa: ");
    if (scanf("%d", &id) != 1) {
        printf("ID khong hop le.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int index = -1;
    for (int i = 0; i < *size; i++) {
        if (list[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay sinh vien co ID = %d.\n", id);
        return;
    }

    // Dồn các phần tử phía sau lên một vị trí
    for (int i = index; i < *size - 1; i++) {
        list[i] = list[i + 1];
    }

    (*size)--;
    printf("Da xoa sinh vien co ID = %d. So luong con lai: %d\n", id, *size);
}

