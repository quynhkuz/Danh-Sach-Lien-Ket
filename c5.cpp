#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 1. Khai báo cấu trúc Node Sách
struct Sach {
    char tenSach[100];
    int soLuong;
    char loaiSach; // Chỉ nhận 'A', 'B', 'C'
    int namXuatBan;
    struct Sach* next;
};

// Hàm tạo một Node sách mới
struct Sach* taoSach(char* ten, int sl, char loai, int nam) {
    struct Sach* moi = (struct Sach*)malloc(sizeof(struct Sach));
    if (moi == NULL) {
        printf("Loi cap phat bo nho!\n");
        return NULL;
    }
    strcpy(moi->tenSach, ten);
    moi->soLuong = sl;
    moi->loaiSach = loai;
    moi->namXuatBan = nam;
    moi->next = NULL;
    return moi;
}

// Bổ sung vào đầu danh sách
void chenDau(struct Sach** head, struct Sach* moi) {
    if (moi == NULL) return;
    moi->next = *head;
    *head = moi;
}

// Bổ sung vào cuối danh sách
void chenCuoi(struct Sach** head, struct Sach* moi) {
    if (moi == NULL) return;
    if (*head == NULL) {
        *head = moi;
        return;
    }
    struct Sach* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = moi;
}

// Hàm phụ trợ xóa ký tự xuống dòng do fgets nhận vào
void xoaXuongDong(char* s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

// 2. Nhập danh sách móc nối n sách từ bàn phím
void nhapDanhSach(struct Sach** head, int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap thong tin cuon sach thu %d ---\n", i + 1);
        
        char ten[100];
        printf("Ten sach: ");
        fgets(ten, sizeof(ten), stdin);
        xoaXuongDong(ten);
        
        int sl;
        printf("So luong: ");
        scanf("%d", &sl);
        
        char loai;
        do {
            printf("Loai sach (A, B hoac C): ");
            scanf(" %c", &loai); // Dấu cách trước %c để bỏ qua ký tự trống/xuống dòng còn sót
            loai = toupper(loai);
        } while (loai != 'A' && loai != 'B' && loai != 'C');
        
        int nam;
        printf("Nam xuat ban: ");
        scanf("%d", &nam);
        getchar(); // Xóa ký tự '\n' còn lại trong bộ đệm để vòng lặp sau fgets không bị trôi
        
        struct Sach* moi = taoSach(ten, sl, loai, nam);
        chenCuoi(head, moi);
    }
}

// 3. In danh sách móc nối ra màn hình
void inDanhSach(struct Sach* head) {
    if (head == NULL) {
        printf("Danh sach sach dang trong!\n");
        return;
    }
    
    printf("\n=================================================================\n");
    printf("%-25s %-12s %-13s %-15s\n", "Ten Sach", "So Luong", "Loai Sach", "Nam Xuat Ban");
    printf("-----------------------------------------------------------------\n");
    
    struct Sach* temp = head;
    while (temp != NULL) {
        printf("%-25s %-12d %-13c %-15d\n", temp->tenSach, temp->soLuong, temp->loaiSach, temp->namXuatBan);
        temp = temp->next;
    }
    printf("=================================================================\n");
}

// 4. Xóa tất cả những cuốn sách xuất bản năm 2010
void xoaSach2010(struct Sach** head) {
    // Xử lý các node cần xóa nằm ngay đầu danh sách
    while (*head != NULL && (*head)->namXuatBan == 2010) {
        struct Sach* xoa = *head;
        *head = (*head)->next;
        free(xoa);
    }
    
    if (*head == NULL) return;
    
    // Xử lý các node phía sau
    struct Sach* prev = *head;
    struct Sach* curr = (*head)->next;
    
    while (curr != NULL) {
        if (curr->namXuatBan == 2010) {
            prev->next = curr->next;
            free(curr);
            curr = prev->next;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// 5. Tính tổng số cuốn sách từng loại và in luôn trong hàm
void tinhTongTungLoai(struct Sach* head) {
    int tongA = 0, tongB = 0, tongC = 0;
    struct Sach* temp = head;
    
    while (temp != NULL) {
        if (temp->loaiSach == 'A') tongA += temp->soLuong;
        else if (temp->loaiSach == 'B') tongB += temp->soLuong;
        else if (temp->loaiSach == 'C') tongC += temp->soLuong;
        temp = temp->next;
    }
    
    printf("\n[KET QUA] Tong so luong sach theo tung loai:\n");
    printf(" - Loai A: %d cuon.\n", tongA);
    printf(" - Loai B: %d cuon.\n", tongB);
    printf(" - Loai C: %d cuon.\n", tongC);
}

// 6. Sắp xếp sách theo số lượng tăng dần (Interchange Sort đổi giá trị)
void sapXepTangDan(struct Sach* head) {
    if (head == NULL || head->next == NULL) return;
    
    for (struct Sach* i = head; i->next != NULL; i = i->next) {
        for (struct Sach* j = i->next; j != NULL; j = j->next) {
            if (i->soLuong > j->soLuong) {
                // Hoán vị TenSach
                char tempTen[100];
                strcpy(tempTen, i->tenSach);
                strcpy(i->tenSach, j->tenSach);
                strcpy(j->tenSach, tempTen);
                
                // Hoán vị SoLuong
                int tempSl = i->soLuong;
                i->soLuong = j->soLuong;
                j->soLuong = tempSl;
                
                // Hoán vị LoaiSach
                char tempLoai = i->loaiSach;
                i->loaiSach = j->loaiSach;
                j->loaiSach = tempLoai;
                
                // Hoán vị NamXuatBan
                int tempNam = i->namXuatBan;
                i->namXuatBan = j->namXuatBan;
                j->namXuatBan = tempNam;
            }
        }
    }
}

// Giải phóng bộ nhớ động khi kết thúc
void giaiPhongDanhSach(struct Sach** head) {
    while (*head != NULL) {
        struct Sach* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// 7. Hàm main thực hiện kịch bản bài toán
int main() {
    struct Sach* danhSachSach = NULL;
    int n;
    
    printf("Nhap so luong cuon sach can quan ly: ");
    scanf("%d", &n);
    getchar(); // Xóa ký tự '\n' sau khi nhập n để không bị lỗi trôi lệnh ở fgets kế tiếp
    
    // Nhập danh sách
    nhapDanhSach(&danhSachSach, n);
    
    // In danh sách ban đầu
    printf("\n--> DANH SACH SACH VUA NHAP:");
    inDanhSach(danhSachSach);
    
    // Tính tổng số lượng từng loại
    tinhTongTungLoai(danhSachSach);
    
    // Sắp xếp tăng dần theo số lượng
    printf("\n--> DANH SACH SACH SAU KHI SAP XEP TANG DAN THEO SO LUONG:");
    sapXepTangDan(danhSachSach);
    inDanhSach(danhSachSach);
    
    // Xóa sách xuất bản năm 2010
    printf("\n--> TIEN HANH XOA CAC CUON SACH XUAT BAN NAM 2010...\n");
    xoaSach2010(&danhSachSach);
    printf("--> DANH SACH SACH SAU KHI XOA:");
    inDanhSach(danhSachSach);
    
    // Dọn dẹp bộ nhớ
    giaiPhongDanhSach(&danhSachSach);
    return 0;
}