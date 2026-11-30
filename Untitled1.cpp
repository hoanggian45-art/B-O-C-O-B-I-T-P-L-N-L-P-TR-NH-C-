#include <stdio.h>#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 100

typedef struct {
    char maSV[10];
    char hoTen[50];
    float diemCC, diemGK, diemCK;
    float diemTK;
    char xepLoai[15];
} SinhVien;

void xoaBoDem(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void docChuoi(const char *nhac, char *s, int size) {
    printf("%s", nhac);
    fgets(s, size, stdin);
    s[strcspn(s, "\n")] = '\0';
}

float nhapDiem(const char *ten) {
    float d;
    int ok;
    do {
        printf("  %s [0-10]: ", ten);
        ok = scanf("%f", &d);
        if (ok != 1) {
            xoaBoDem();
            printf("  Gia tri khong phai so, nhap lai!\n");
            d = -1;
        } else if (d < 0 || d > 10) {
            printf("  Diem phai nam trong doan [0; 10], nhap lai!\n");
        }
    } while (d < 0 || d > 10);
    xoaBoDem();
    return d;
}

SinhVien *timSV(SinhVien a[], int n, const char *ma) {
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].maSV, ma) == 0)
            return &a[i];
    return NULL;
}

void xepLoai(SinhVien *sv) {
    float d = sv->diemTK;
    if (d >= 8.0f)      strcpy(sv->xepLoai, "Gioi");
    else if (d >= 6.5f) strcpy(sv->xepLoai, "Kha");
    else if (d >= 5.0f) strcpy(sv->xepLoai, "Trung binh");
    else if (d >= 4.0f) strcpy(sv->xepLoai, "Yeu");
    else                strcpy(sv->xepLoai, "Kem");
}

void tinhDiem(SinhVien *sv) {
    float tk = 0.1f * sv->diemCC + 0.3f * sv->diemGK + 0.6f * sv->diemCK;
    sv->diemTK = roundf(tk * 100.0f) / 100.0f;
    xepLoai(sv);
}

void nhapDS(SinhVien a[], int *n) {
    int k;
    do {
        printf("Nhap so sinh vien muon them (toi da %d): ", MAX - *n);
        if (scanf("%d", &k) != 1) { xoaBoDem(); k = -1; continue; }
        xoaBoDem();
        if (k < 0 || k > MAX - *n) printf("So luong khong hop le!\n");
    } while (k < 0 || k > MAX - *n);

    for (int i = 0; i < k; i++) {
        SinhVien sv;
        printf("\n--- Sinh vien thu %d ---\n", *n + 1);
        for (;;) {
            docChuoi("  Ma SV: ", sv.maSV, sizeof(sv.maSV));
            if (strlen(sv.maSV) == 0)
                printf("  Ma SV khong duoc rong!\n");
            else if (timSV(a, *n, sv.maSV) != NULL)
                printf("  Ma SV da ton tai, nhap ma khac!\n");
            else
                break;
        }
        docChuoi("  Ho ten: ", sv.hoTen, sizeof(sv.hoTen));
        sv.diemCC = nhapDiem("Diem chuyen can");
        sv.diemGK = nhapDiem("Diem giua ky");
        sv.diemCK = nhapDiem("Diem cuoi ky");
        tinhDiem(&sv);
        a[*n] = sv;
        (*n)++;
    }
}

void inDS(SinhVien a[], int n) {
    if (n == 0) { printf("Danh sach rong!\n"); return; }
    printf("\n%-4s %-8s %-25s %6s %6s %6s %6s  %-10s\n",
           "STT", "Ma SV", "Ho ten", "CC", "GK", "CK", "TK", "Xep loai");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-4d %-8s %-25s %6.1f %6.1f %6.1f %6.2f  %-10s\n",
               i + 1, a[i].maSV, a[i].hoTen,
               a[i].diemCC, a[i].diemGK, a[i].diemCK,
               a[i].diemTK, a[i].xepLoai);
}

void tinhTatCa(SinhVien a[], int n) {
    for (int i = 0; i < n; i++)
        tinhDiem(&a[i]);
    printf("Da tinh diem tong ket va xep loai cho %d sinh vien.\n", n);
}

void timVaSua(SinhVien a[], int n) {
    char ma[10];
    docChuoi("Nhap ma SV can tim: ", ma, sizeof(ma));
    SinhVien *sv = timSV(a, n, ma);
    if (sv == NULL) { printf("Khong tim thay sinh vien %s!\n", ma); return; }

    printf("Tim thay: %s - %s | CC=%.1f GK=%.1f CK=%.1f | TK=%.2f (%s)\n",
           sv->maSV, sv->hoTen, sv->diemCC, sv->diemGK, sv->diemCK,
           sv->diemTK, sv->xepLoai);

    char c;
    printf("Ban co muon sua diem? (y/n): ");
    scanf(" %c", &c);
    xoaBoDem();
    if (c == 'y' || c == 'Y') {
        sv->diemCC = nhapDiem("Diem chuyen can moi");
        sv->diemGK = nhapDiem("Diem giua ky moi");
        sv->diemCK = nhapDiem("Diem cuoi ky moi");
        tinhDiem(sv);
        printf("Da cap nhat: TK=%.2f, xep loai %s\n", sv->diemTK, sv->xepLoai);
    }
}

void xoaSV(SinhVien a[], int *n) {
    char ma[10];
    docChuoi("Nhap ma SV can xoa: ", ma, sizeof(ma));
    int vt = -1;
    for (int i = 0; i < *n; i++)
        if (strcmp(a[i].maSV, ma) == 0) { vt = i; break; }
    if (vt == -1) { printf("Khong tim thay sinh vien %s!\n", ma); return; }

    for (int i = vt; i < *n - 1; i++)
        a[i] = a[i + 1];
    (*n)--;
    printf("Da xoa sinh vien %s.\n", ma);
}

void sapXep(SinhVien a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j].diemTK < a[j + 1].diemTK) {
                SinhVien tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
    printf("Da sap xep giam dan theo diem tong ket.\n");
}

void thongKe(SinhVien a[], int n) {
    if (n == 0) { printf("Danh sach rong!\n"); return; }
    int gioi = 0, kha = 0, tb = 0, yeu = 0, kem = 0;
    float max = a[0].diemTK;

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].xepLoai, "Gioi") == 0)            gioi++;
        else if (strcmp(a[i].xepLoai, "Kha") == 0)        kha++;
        else if (strcmp(a[i].xepLoai, "Trung binh") == 0) tb++;
        else if (strcmp(a[i].xepLoai, "Yeu") == 0)        yeu++;
        else                                              kem++;
        if (a[i].diemTK > max) max = a[i].diemTK;
    }

    printf("\n== So sinh vien theo loai ==\n");
    printf("Gioi: %d | Kha: %d | Trung binh: %d | Yeu: %d | Kem: %d\n",
           gioi, kha, tb, yeu, kem);

    printf("\n== Sinh vien co diem cao nhat (%.2f) ==\n", max);
    for (int i = 0; i < n; i++)
        if (a[i].diemTK == max)
            printf("  %s - %s\n", a[i].maSV, a[i].hoTen);

    printf("\n== Sinh vien phai hoc lai (Kem) ==\n");
    int dem = 0;
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].xepLoai, "Kem") == 0) {
            printf("  %s - %s (TK=%.2f)\n", a[i].maSV, a[i].hoTen, a[i].diemTK);
            dem++;
        }
    if (dem == 0) printf("  Khong co.\n");
}

int main(void) {
    SinhVien ds[MAX];
    int n = 0, chon;

    do {
        printf("\n========== QUAN LY DIEM LOP CNTT-K18 ==========\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Tinh diem tong ket & xep loai\n");
        printf("4. Tim kiem / sua diem theo ma\n");
        printf("5. Xoa sinh vien theo ma\n");
        printf("6. Sap xep giam dan theo diem TK\n");
        printf("7. Thong ke\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        if (scanf("%d", &chon) != 1) { xoaBoDem(); chon = -1; }
        else xoaBoDem();

        switch (chon) {
            case 1: nhapDS(ds, &n);        break;
            case 2: inDS(ds, n);           break;
            case 3: tinhTatCa(ds, n);      break;
            case 4: timVaSua(ds, n);       break;
            case 5: xoaSV(ds, &n);         break;
            case 6: sapXep(ds, n);         break;
            case 7: thongKe(ds, n);        break;
            case 0: printf("Tam biet!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);

    return 0;
}
