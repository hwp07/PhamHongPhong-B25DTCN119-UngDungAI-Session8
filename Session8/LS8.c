// Chương trình: Đọc dữ liệu sinh viên từ file (classA.txt, classB.txt, classC.txt, ...)
// và in danh sách sinh viên ra màn hình, đồng thời tính GPA trung bình của lớp.
// YÊU CẦU: Comment cực kỳ chi tiết cho từng bước xử lý, đặc biệt là xử lý file và kiểm tra lỗi.

#include <stdio.h>   // Thư viện chuẩn cho các hàm nhập/xuất (printf, scanf, fgets, fopen, ...)
#include <stdlib.h>  // Thư viện chuẩn cho các hàm tiện ích (atof, exit, ...)
#include <string.h>  // Thư viện xử lý chuỗi (strlen, strtok, strchr, ...)

// Hàm tiện ích: loại bỏ ký tự xuống dòng '\n' ở cuối chuỗi (nếu có)
void remove_newline(char *str) {
    // Nếu con trỏ NULL thì không làm gì để tránh lỗi truy cập bộ nhớ
    if (str == NULL) {
        return;
    }

    // Duyệt từng ký tự trong chuỗi cho tới khi gặp '\0' (kết thúc chuỗi)
    for (int i = 0; str[i] != '\0'; i++) {
        // Nếu gặp ký tự xuống dòng '\n' thì thay bằng ký tự kết thúc chuỗi '\0'
        if (str[i] == '\n') {
            str[i] = '\0';
            break; // Thoát vòng lặp vì ta chỉ cần bỏ ký tự '\n' đầu tiên
        }
    }
}

// Hàm tiện ích: loại bỏ khoảng trắng ở đầu và cuối chuỗi
// (dùng để xử lý chuỗi GPA sau khi tách bằng strtok)
void trim(char *str) {
    if (str == NULL) {
        return;
    }

    // Bỏ khoảng trắng ở đầu chuỗi
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t') {
        start++;
    }

    // Nếu chuỗi toàn khoảng trắng, trả về chuỗi rỗng
    if (str[start] == '\0') {
        str[0] = '\0';
        return;
    }

    // Tìm vị trí cuối cùng không phải khoảng trắng
    int end = strlen(str) - 1;
    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\n' || str[end] == '\r')) {
        end--;
    }

    // Dịch chuỗi về đầu (nếu cần) và thêm ký tự kết thúc
    int j = 0;
    for (int i = start; i <= end; i++) {
        str[j++] = str[i];
    }
    str[j] = '\0'; // Kết thúc chuỗi
}

int main() {
    // Khai báo biến để lưu tên file người dùng nhập vào
    // 256 ký tự là đủ rộng để chứa tên file thông thường
    char filename[256];

    // In thông báo hướng dẫn cho người dùng
    printf("Nhap ten file lop (vi du: classA.txt, classB.txt, classC.txt): ");

    // Sử dụng fgets để đọc cả dòng người dùng nhập (bao gồm cả khoảng trắng nếu có)
    // stdin: luồng nhập chuẩn (từ bàn phím)
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        // Nếu fgets trả về NULL, có nghĩa là xảy ra lỗi khi đọc từ bàn phím
        printf("Loi: Khong the doc ten file tu ban phim.\n");
        return 1; // Kết thúc chương trình với mã lỗi 1
    }

    // Loại bỏ ký tự xuống dòng '\n' ở cuối chuỗi tên file (nếu người dùng nhấn Enter)
    remove_newline(filename);

    // Mở file ở chế độ đọc ("r" = read)
    // fopen trả về con trỏ FILE* nếu thành công, hoặc NULL nếu thất bại
    FILE *fp = fopen(filename, "r");

    // Kiểm tra lỗi: nếu fopen trả về NULL thì nghĩa là file không mở được
    // Nguyên nhân có thể: tên file sai, file không tồn tại, không có quyền đọc, ...
    if (fp == NULL) {
        printf("Loi: Khong the mo file '%s'. Vui long kiem tra lai ten file hoac duong dan.\n", filename);
        // Kết thúc chương trình với mã lỗi 1 để báo cho hệ điều hành biết có lỗi xảy ra
        return 1;
    }

    // Nếu đến đây nghĩa là file đã mở thành công
    printf("\n=== Noi dung file '%s' ===\n\n", filename);

    // Biến dùng để đọc từng dòng trong file
    // 512 ký tự để đủ chứa một dòng bảng sinh viên
    char line[512];

    // Các biến dùng để tính GPA trung bình
    double sum_gpa = 0.0;   // Tổng GPA của tất cả sinh viên trong file
    int count_student = 0;  // Số lượng sinh viên (số dòng chứa thông tin sinh viên)

    // Đọc file từng dòng bằng fgets
    // fgets trả về NULL khi gặp EOF (End Of File) hoặc có lỗi khi đọc
    while (fgets(line, sizeof(line), fp) != NULL) {
        // In nguyên dòng vừa đọc được ra màn hình
        // Lưu ý: dòng đã bao gồm ký tự '\n' ở cuối (nếu trong file có)
        printf("%s", line);

        // Ta sẽ cố gắng phát hiện những dòng chứa thông tin sinh viên
        // để trích xuất GPA và tính trung bình.
        //
        // Dựa vào format file kiểu bảng:
        //   +-----+------------------+------+-------+
        //   | ID  |      Name        | Age  |  GPA  |
        //   +-----+------------------+------+-------+
        //   | 001 | Nguyen Van A     | 20   |  3.20 |
        //   ...
        //
        // Các dòng chứa sinh viên đều:
        //  - Có ký tự '|' (phân tách cột)
        //  - Có ký tự '.' trong GPA (ví dụ 3.20)

        // Nếu dòng KHÔNG chứa ký tự '|' hoặc KHÔNG chứa dấu '.' thì gần như chắc chắn
        // đó là dòng khung bảng (----) hoặc header, ta bỏ qua.
        if (strchr(line, '|') == NULL || strchr(line, '.') == NULL) {
            continue; // chuyển sang dòng tiếp theo
        }

        // Đến đây: dòng có cả '|' và '.', nhiều khả năng là dòng có dữ liệu sinh viên.
        // Ta sẽ tạo một bản sao của dòng để token hóa bằng strtok,
        // vì strtok sẽ thay đổi nội dung chuỗi gốc.
        char line_copy[512];
        strcpy(line_copy, line); // sao chép nội dung từ line sang line_copy

        // Sử dụng strtok để tách chuỗi theo dấu '|'
        // Cấu trúc của dòng sau khi tách:
        // token 0: phần khoảng trắng trước cột ID (ví dụ: " ")
        // token 1: ID (ví dụ: " 001 ")
        // token 2: Name (ví dụ: " Nguyen Van A     ")
        // token 3: Age (ví dụ: " 20   ")
        // token 4: GPA (ví dụ: "  3.20 ")
        // token 5: phần sau cùng (thường là chuỗi rỗng hoặc chỉ chứa khoảng trắng)

        char *token = strtok(line_copy, "|"); // Lấy token đầu tiên
        int column_index = 0;                 // Đếm vị trí cột hiện tại
        double gpa_value = 0.0;               // Biến tạm lưu GPA lấy được từ dòng
        int found_gpa = 0;                    // Cờ đánh dấu đã tìm thấy GPA hay chưa

        // Lặp qua các token cho đến khi hết (strtok trả về NULL)
        while (token != NULL) {
            // Nếu đây là cột thứ 4 (tính từ 0) thì đó chính là cột GPA
            if (column_index == 4) {
                // Loại bỏ khoảng trắng hai đầu token
                trim(token);

                // Nếu sau khi trim mà chuỗi còn lại không rỗng thì ta chuyển sang số thực
                if (token[0] != '\0') {
                    // atof: chuyển chuỗi sang số thực (double)
                    gpa_value = atof(token);
                    found_gpa = 1; // đánh dấu là đã lấy được GPA
                }

                // Có thể thoát vòng lặp ở đây vì ta không cần các cột sau nữa
                break;
            }

            // Nếu chưa đến cột GPA thì tiếp tục lấy token tiếp theo
            token = strtok(NULL, "|"); // Lấy token tiếp theo trong cùng chuỗi
            column_index++;            // Tăng chỉ số cột
        }

        // Sau vòng lặp, nếu found_gpa == 1 nghĩa là ta đã lấy được GPA từ dòng này
        if (found_gpa) {
            sum_gpa += gpa_value;  // Cộng dồn vào tổng GPA
            count_student++;       // Tăng số sinh viên đã đọc
        }
    }

    // ĐÓNG FILE sau khi đọc xong
    // Rất quan trọng để giải phóng tài nguyên hệ thống (handle file, bộ nhớ buffer, ...)
    fclose(fp);

    // Sau khi duyệt hết file:
    // Nếu count_student > 0, ta tính GPA trung bình = sum_gpa / count_student
    printf("\n");
    if (count_student > 0) {
        double average_gpa = sum_gpa / count_student; // Công thức trung bình cộng
        printf("So sinh vien: %d\n", count_student);
        printf("GPA trung binh cua lop: %.2f\n", average_gpa);
    } else {
        // Trường hợp không tìm thấy dòng sinh viên nào (ví dụ file chỉ chứa header)
        printf("Khong tim thay du lieu sinh vien hop le trong file.\n");
    }

    // Trả về 0 để báo cho hệ điều hành biết chương trình kết thúc thành công
    return 0;
}

