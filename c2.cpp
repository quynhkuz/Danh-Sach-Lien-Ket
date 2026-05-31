#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Định nghĩa cấu trúc Sach
typedef struct {
    char TenSach[100];
    char TacGia[100];
    int NamXuatBan;
} Sach;

// a. Hàm nhập vào một dãy n cuốn sách và cấp phát bộ nhớ động
void Nhap(int *n, Sach **A) {
    printf("Nhập số lượng cuốn sách n: ");
    scanf("%d", n);
    getchar(); // Xóa bộ nhớ đệm (tránh trôi lệnh khi nhập chuỗi phía sau)

    // Cấp phát bộ nhớ động cho con trỏ Sach thông qua *A
    // Sử dụng (*n) vì n ở đây là con trỏ lưu địa chỉ của biến n trong hàm main
    *A = (Sach*)malloc((*n) * sizeof(Sach));
    
    if (*A == NULL) {
        printf("Cấp phát bộ nhớ thất bại!\n");
        exit(1);
    }

    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhập thông tin cuốn sách thứ %d ---\n", i + 1);
        
        printf("Tên sách: ");
        fgets((*A)[i].TenSach, sizeof((*A)[i].TenSach), stdin);
        (*A)[i].TenSach[strcspn((*A)[i].TenSach, "\n")] = '\0'; // Xóa ký tự \n ở cuối chuỗi

        printf("Tác giả: ");
        fgets((*A)[i].TacGia, sizeof((*A)[i].TacGia), stdin);
        (*A)[i].TacGia[strcspn((*A)[i].TacGia, "\n")] = '\0'; // Xóa ký tự \n ở cuối chuỗi

        printf("Năm xuất bản: ");
        scanf("%d", &(*A)[i].NamXuatBan);
        getchar(); // Xóa bộ nhớ đệm sau khi nhập số
    }
}

// b. Xuất ra màn hình thông tin n cuốn sách
void Xuat(int n, Sach A[]) {
    printf("\n================ DẦN SÁCH SÁCH ================\n");
    printf("%-5s %-30s %-25s %-10s\n", "STT", "Tên Sách", "Tác Giả", "Năm XB");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-30s %-25s %-10d\n", i + 1, A[i].TenSach, A[i].TacGia, A[i].NamXuatBan);
    }
}

// c. Nhập tên tác giả và đếm số lượng sách của tác giả đó
int DemSach(int n, Sach *a) {
    char tg[100];
    printf("Nhập tên tác giả cần đếm: ");
    fgets(tg, sizeof(tg), stdin);
    tg[strcspn(tg, "\n")] = '\0'; // Xóa ký tự \n

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].TacGia, tg) == 0) {
            count++;
        }
    }
    return count;
}

// d. Thống kê số lượng sách theo từng năm xuất bản
void ThongKe(int n, Sach *a) {
    printf("\n--- THỐNG KÊ THEO NĂM XUẤT BẢN ---\n");
    
    // Mảng đánh dấu để tránh thống kê trùng lặp một năm nhiều lần
    int *daDanhDau = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        if (daDanhDau[i] == 0) {
            int count = 1;
            for (int j = i + 1; j < n; j++) {
                if (a[i].NamXuatBan == a[j].NamXuatBan) {
                    count++;
                    daDanhDau[j] = 1; // Đánh dấu sách này thuộc năm đã đếm
                }
            }
            printf("%d: %d cuốn\n", a[i].NamXuatBan, count);
        }
    }
    free(daDanhDau); // Giải phóng mảng đánh dấu phụ
}

// e. Hàm hiển thị menu và trả về lựa chọn
int Menu() {
    int chon;
    printf("\n========= MENU QUẢN LÝ SÁCH =========\n");
    printf("1. Nhập n cuốn sách\n");
    printf("2. Xuất n cuốn sách\n");
    printf("3. Đếm theo tác giả\n");
    printf("4. Thống kê\n");
    printf("5. Thoát\n");
    printf("Lựa chọn của bạn [1...5]: ");
    scanf("%d", &chon);
    getchar(); // Xóa bộ nhớ đệm
    return chon;
}

// Hàm main điều khiển chương trình
int main() {
    int n = 0;
    Sach *A = NULL; // Con trỏ quản lý mảng cấu trúc sách
    int luaChon;

    do {
        luaChon = Menu();
        switch (luaChon) {
            case 1:
                // Nếu đã nhập trước đó, giải phóng bộ nhớ cũ trước khi nhập mới
                if (A != NULL) {
                    free(A);
                    A = NULL;
                }
                Nhap(&n, &A);
                break;
            case 2:
                if (n > 0 && A != NULL) {
                    Xuat(n, A);
                } else {
                    printf("Danh sách trống! Vui lòng chọn 1 để nhập dữ liệu trước.\n");
                }
                break;
            case 3:
                if (n > 0 && A != NULL) {
                    int sdt = DemSach(n, A);
                    printf("=> Tác giả này có: %d cuốn sách.\n", sdt);
                } else {
                    printf("Danh sách trống!\n");
                }
                break;
            case 4:
                if (n > 0 && A != NULL) {
                    ThongKe(n, A);
                } else {
                    printf("Danh sách trống!\n");
                }
                break;
            case 5:
                printf("Chương trình kết thúc. Tạm biệt!\n");
                break;
            default:
                printf("Lựa chọn không hợp lệ! Vui lòng chọn lại từ 1 đến 5.\n");
        }
    } while (luaChon != 5);

    // Giải phóng bộ nhớ động trước khi thoát hẳn chương trình
    if (A != NULL) {
        free(A);
    }
    return 0;
}