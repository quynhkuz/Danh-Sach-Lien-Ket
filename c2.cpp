#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dinh nghia cau truc Sach
typedef struct {
    char TenSach[100];
    char TacGia[100];
    int NamXuatBan;
} Sach;

// a. Ham nhap vao mot day n cuon sach va cap phat bo nho dong
void Nhap(int *n, Sach **A) {
    printf("Nhap so luong cuon sach n: ");
    scanf("%d", n);
    getchar();

    *A = (Sach*)malloc((*n) * sizeof(Sach));

    if (*A == NULL) {
        printf("Cap phat bo nho that bai!\n");
        exit(1);
    }

    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap thong tin cuon sach thu %d ---\n", i + 1);

        printf("Ten sach: ");
        fgets((*A)[i].TenSach, sizeof((*A)[i].TenSach), stdin);
        (*A)[i].TenSach[strcspn((*A)[i].TenSach, "\n")] = '\0';

        printf("Tac gia: ");
        fgets((*A)[i].TacGia, sizeof((*A)[i].TacGia), stdin);
        (*A)[i].TacGia[strcspn((*A)[i].TacGia, "\n")] = '\0';

        printf("Nam xuat ban: ");
        scanf("%d", &(*A)[i].NamXuatBan);
        getchar();
    }
}

// b. Xuat ra man hinh thong tin n cuon sach
void Xuat(int n, Sach A[]) {
    printf("\n================ DANH SACH SACH ================\n");
    printf("%-5s %-30s %-25s %-10s\n", "STT", "Ten Sach", "Tac Gia", "Nam XB");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-30s %-25s %-10d\n",
               i + 1,
               A[i].TenSach,
               A[i].TacGia,
               A[i].NamXuatBan);
    }
}

// c. Nhap ten tac gia va dem so luong sach cua tac gia do
int DemSach(int n, Sach *a) {
    char tg[100];

    printf("Nhap ten tac gia can dem: ");
    fgets(tg, sizeof(tg), stdin);
    tg[strcspn(tg, "\n")] = '\0';

    int count = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].TacGia, tg) == 0) {
            count++;
        }
    }

    return count;
}

// d. Thong ke so luong sach theo tung nam xuat ban
void ThongKe(int n, Sach *a) {
    printf("\n--- THONG KE THEO NAM XUAT BAN ---\n");

    int *daDanhDau = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        if (daDanhDau[i] == 0) {
            int count = 1;

            for (int j = i + 1; j < n; j++) {
                if (a[i].NamXuatBan == a[j].NamXuatBan) {
                    count++;
                    daDanhDau[j] = 1;
                }
            }

            printf("%d: %d cuon\n", a[i].NamXuatBan, count);
        }
    }

    free(daDanhDau);
}

// e. Ham hien thi menu va tra ve lua chon
int Menu() {
    int chon;

    printf("\n========= MENU QUAN LY SACH =========\n");
    printf("1. Nhap n cuon sach\n");
    printf("2. Xuat n cuon sach\n");
    printf("3. Dem theo tac gia\n");
    printf("4. Thong ke\n");
    printf("5. Thoat\n");
    printf("Lua chon cua ban [1...5]: ");

    scanf("%d", &chon);
    getchar();

    return chon;
}

// Ham main dieu khien chuong trinh
int main() {
    int n = 0;
    Sach *A = NULL;
    int luaChon;

    do {
        luaChon = Menu();

        switch (luaChon) {
            case 1:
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
                    printf("Danh sach trong! Vui long chon 1 de nhap du lieu truoc.\n");
                }
                break;

            case 3:
                if (n > 0 && A != NULL) {
                    int sdt = DemSach(n, A);
                    printf("=> Tac gia nay co: %d cuon sach.\n", sdt);
                } else {
                    printf("Danh sach trong!\n");
                }
                break;

            case 4:
                if (n > 0 && A != NULL) {
                    ThongKe(n, A);
                } else {
                    printf("Danh sach trong!\n");
                }
                break;

            case 5:
                printf("Chuong trinh ket thuc. Tam biet!\n");
                break;

            default:
                printf("Lua chon khong hop le! Vui long chon lai tu 1 den 5.\n");
        }

    } while (luaChon != 5);

    if (A != NULL) {
        free(A);
    }

    return 0;
}