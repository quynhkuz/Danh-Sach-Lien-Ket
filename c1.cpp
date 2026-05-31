#include <stdio.h>
#include <stdlib.h>

// a. Hàm nhập vào một dãy n số thực và cấp phát bộ nhớ động
int Nhap(float **a) {
    int n;
    printf("Nhap so phan tu n: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        *a = NULL;
        return 0;
    }
    
    *a = (float *)malloc((n + 1) * sizeof(float));
    if (*a == NULL) {
        printf("Cap phat bo nho that bai!\n");
        return 0;
    }
    
    for (int i = 0; i < n; i++) {
        printf("Nhap a[%d]: ", i);
        scanf("%f", &(*a)[i]); // Hoặc scanf("%f", *a + i);
    }
    return n;
}

// Hàm bổ sung: Xuất dãy số (Dùng cho chức năng số 2 trong Menu)
void Xuat(int n, float *a) {
    if (n <= 0 || a == NULL) {
        printf("Day so dang rong! Vui long nhap day so truoc.\n");
        return;
    }
    printf("Day so hien tai: ");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", a[i]);
    }
    printf("\n");
}

// b. Hàm tìm max của những phần tử dương
int MaxDuong(int n, float *a, float *max) {
    if (n <= 0 || a == NULL) return 0;
    
    int flag = 0; // Biến đánh dấu xem đã tìm thấy số dương nào chưa
    for (int i = 0; i < n; i++) {
        if (a[i] > 0) {
            if (flag == 0 || a[i] > *max) {
                *max = a[i];
                flag = 1; // Đã tìm thấy ít nhất 1 số dương
            }
        }
    }
    return flag; 
}

// c. Kiểm tra dãy có tính chất Fibonacci không
int Fibo(int n, float *a) {
    // Nếu dãy có ít hơn 3 phần tử thì mặc định thỏa mãn tính chất (hoặc tùy quy ước)
    if (n < 3) return 1; 
    
    // Kiểm tra từ phần tử thứ 3 (chỉ số 2) trở đi
    for (int i = 2; i < n; i++) {
        if (a[i] != (a[i - 1] + a[i - 2])) {
            return 0; // Không thỏa mãn
        }
    }
    return 1; // Thỏa mãn
}

// d. Hàm tạo mục lựa chọn (Menu)
int Menu() {
    int chon;
    printf("\n================ MENU ================\n");
    printf("1. Nhap day so\n");
    printf("2. Xuat day so\n");
    printf("3. Tim gia tri duong lon nhat (Max Duong)\n");
    printf("4. Kiem tra tinh chat Fibonacci\n");
    printf("5. Thoat chuong trinh\n");
    printf("======================================\n");
    printf("Lua chon cua ban [1...5]: ");
    scanf("%d", &chon);
    return chon;
}

// Hàm main thực hiện điều khiển toàn bộ thao tác
int main() {
    float *a = NULL;
    int n = 0;
    int chon;
    float max_duong;

    do {
        chon = Menu();
        switch (chon) {
            case 1:
                // Giải phóng bộ nhớ cũ nếu có trước khi nhập mới
                if (a != NULL) free(a); 
                n = Nhap(&a);
                if (n > 0) {
                    printf("Nhap du lieu thanh cong!\n");
                }
                break;
            case 2:
                Xuat(n, a);
                break;
            case 3:
                if (MaxDuong(n, a, &max_duong) == 1) {
                    printf("Gia tri duong lon nhat trong mang la: %.2f\n", max_duong);
                } else {
                    printf("Mang khong co so duong nao!\n");
                }
                break;
            case 4:
                if (n == 0) {
                    printf("Mang dang rong!\n");
                } else if (Fibo(n, a) == 1) {
                    printf("Day vua nhap CO tinh chat Fibonacci.\n");
                } else {
                    printf("Day vua nhap KHONG CO tinh chat Fibonacci.\n");
                }
                break;
            case 5:
                printf("Cam on ban da su dung chuong trinh. Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le! Vui long chon lai tu 1 den 5.\n");
        }
    } while (chon != 5);

    // Giải phóng bộ nhớ động trước khi kết thúc chương trình
    if (a != NULL) {
        free(a);
    }
    return 0;
}