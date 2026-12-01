#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char hoTen[50];
    char sdt[11];
    char email[50];
    int nhom;
    int yeuThich;
} LienHe;

void xoaBoDem() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void nhapChuoi(char s[], int size) {
    fgets(s, size, stdin);
    int len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

int kiemTraSDT(char sdt[]) {
    int i;
    if (strlen(sdt) != 10) {
        return 0;
    }
    if (sdt[0] != '0') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (sdt[i] < '0' || sdt[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int timSDT(LienHe ds[], int n, char sdt[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(ds[i].sdt, sdt) == 0) {
            return i;
        }
    }
    return -1;
}

char* layTen(char *hoTen) {
    char *p = strrchr(hoTen, ' ');
    if (p == NULL) {
        return hoTen;
    }
    return p + 1;
}

void inMotLienHe(LienHe lh) {
    printf("%-25s %-12s %-25s ", lh.hoTen, lh.sdt, lh.email);
    if (lh.nhom == 1) printf("%-10s", "Gia dinh");
    else if (lh.nhom == 2) printf("%-10s", "Ban be");
    else printf("%-10s", "Cong viec");
    if (lh.yeuThich == 1) printf(" *");
    printf("\n");
}

void inTieuDe() {
    printf("%-25s %-12s %-25s %-10s YT\n", "Ho ten", "SDT", "Email", "Nhom");
}

void themLienHe(LienHe ds[], int *n) {
    LienHe lh;
    char sdt[50];

    if (*n >= MAX) {
        printf("Danh ba da day!\n");
        return;
    }

    printf("Nhap so dien thoai: ");
    nhapChuoi(sdt, 50);
    if (kiemTraSDT(sdt) == 0) {
        printf("So dien thoai phai co 10 chu so va bat dau bang 0\n");
        return;
    }
    if (timSDT(ds, *n, sdt) != -1) {
        printf("So dien thoai bi trung!\n");
        return;
    }
    strcpy(lh.sdt, sdt);

    printf("Nhap ho ten: ");
    nhapChuoi(lh.hoTen, 50);
    printf("Nhap email: ");
    nhapChuoi(lh.email, 50);

    do {
        printf("Nhap nhom (1: Gia dinh, 2: Ban be, 3: Cong viec): ");
        scanf("%d", &lh.nhom);
        xoaBoDem();
    } while (lh.nhom < 1 || lh.nhom > 3);

    do {
        printf("Yeu thich? (1: co, 0: khong): ");
        scanf("%d", &lh.yeuThich);
        xoaBoDem();
    } while (lh.yeuThich != 0 && lh.yeuThich != 1);

    ds[*n] = lh;
    (*n)++;
    printf("Them thanh cong!\n");
}

void suaLienHe(LienHe ds[], int n) {
    char sdt[50];
    int vt;

    printf("Nhap sdt can sua: ");
    nhapChuoi(sdt, 50);
    vt = timSDT(ds, n, sdt);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    printf("Nhap ho ten moi: ");
    nhapChuoi(ds[vt].hoTen, 50);
    printf("Nhap email moi: ");
    nhapChuoi(ds[vt].email, 50);
    do {
        printf("Nhap nhom moi (1: Gia dinh, 2: Ban be, 3: Cong viec): ");
        scanf("%d", &ds[vt].nhom);
        xoaBoDem();
    } while (ds[vt].nhom < 1 || ds[vt].nhom > 3);
    do {
        printf("Yeu thich? (1: co, 0: khong): ");
        scanf("%d", &ds[vt].yeuThich);
        xoaBoDem();
    } while (ds[vt].yeuThich != 0 && ds[vt].yeuThich != 1);
    printf("Sua thanh cong!\n");
}

void xoaLienHe(LienHe ds[], int *n, int viTri) {
    int i;
    for (i = viTri; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }
    (*n)--;
}

void xoaTheoSDT(LienHe ds[], int *n) {
    char sdt[50];
    int vt;

    printf("Nhap sdt can xoa: ");
    nhapChuoi(sdt, 50);
    vt = timSDT(ds, *n, sdt);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }
    xoaLienHe(ds, n, vt);
    printf("Xoa thanh cong!\n");
}

void timKiem(LienHe ds[], int n) {
    char tuKhoa[50];
    int i, dem = 0;

    printf("Nhap mot phan ten hoac sdt can tim: ");
    nhapChuoi(tuKhoa, 50);

    for (i = 0; i < n; i++) {
        if (strstr(ds[i].hoTen, tuKhoa) != NULL || strstr(ds[i].sdt, tuKhoa) != NULL) {
            if (dem == 0) {
                inTieuDe();
            }
            inMotLienHe(ds[i]);
            dem++;
        }
    }
    if (dem == 0) {
        printf("Khong co ket qua!\n");
    }
}

void sapXep(LienHe ds[], int n) {
    int i, j;
    LienHe tam;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (strcmp(layTen(ds[j].hoTen), layTen(ds[j + 1].hoTen)) > 0) {
                tam = ds[j];
                ds[j] = ds[j + 1];
                ds[j + 1] = tam;
            }
        }
    }
    printf("Da sap xep xong!\n");
}

void hienThiTatCa(LienHe ds[], int n) {
    int i;
    if (n == 0) {
        printf("Danh ba trong!\n");
        return;
    }
    inTieuDe();
    for (i = 0; i < n; i++) {
        inMotLienHe(ds[i]);
    }
}

void hienThiTheoNhom(LienHe ds[], int n) {
    int nhom, i, dem = 0;

    do {
        printf("Chon nhom (1: Gia dinh, 2: Ban be, 3: Cong viec): ");
        scanf("%d", &nhom);
        xoaBoDem();
    } while (nhom < 1 || nhom > 3);

    for (i = 0; i < n; i++) {
        if (ds[i].nhom == nhom) {
            if (dem == 0) {
                inTieuDe();
            }
            inMotLienHe(ds[i]);
            dem++;
        }
    }
    if (dem == 0) {
        printf("Nhom nay chua co lien he!\n");
    }
}

void hienThiYeuThich(LienHe ds[], int n) {
    int i, dem = 0;
    for (i = 0; i < n; i++) {
        if (ds[i].yeuThich == 1) {
            if (dem == 0) {
                inTieuDe();
            }
            inMotLienHe(ds[i]);
            dem++;
        }
    }
    if (dem == 0) {
        printf("Chua co lien he yeu thich!\n");
    }
}

void thongKeNhaMang(LienHe ds[], int n) {
    int viettel = 0, mobi = 0, vina = 0, vnmobile = 0, gmobile = 0, khac = 0;
    int i, dau;

    for (i = 0; i < n; i++) {
        dau = (ds[i].sdt[1] - '0') * 10 + (ds[i].sdt[2] - '0');

        if ((dau >= 32 && dau <= 39) || dau == 86 || dau == 96 || dau == 97 || dau == 98) {
            viettel++;
        } else if (dau == 70 || (dau >= 76 && dau <= 79) || dau == 89 || dau == 90 || dau == 93) {
            mobi++;
        } else if ((dau >= 81 && dau <= 85) || dau == 88 || dau == 91 || dau == 94) {
            vina++;
        } else if (dau == 52 || dau == 56 || dau == 58 || dau == 92) {
            vnmobile++;
        } else if (dau == 59 || dau == 99) {
            gmobile++;
        } else {
            khac++;
        }
    }

    printf("Viettel      : %d\n", viettel);
    printf("MobiFone     : %d\n", mobi);
    printf("VinaPhone    : %d\n", vina);
    printf("Vietnamobile : %d\n", vnmobile);
    printf("Gmobile      : %d\n", gmobile);
    printf("Khac         : %d\n", khac);
}

int main() {
    LienHe ds[MAX];
    int n = 0;
    int chon;

    do {
        printf("\n===== DANH BA DIEN THOAI =====\n");
        printf("1. Them lien he\n");
        printf("2. Sua lien he\n");
        printf("3. Xoa lien he\n");
        printf("4. Tim kiem\n");
        printf("5. Sap xep theo ten\n");
        printf("6. Hien thi tat ca\n");
        printf("7. Hien thi theo nhom\n");
        printf("8. Hien thi yeu thich\n");
        printf("9. Thong ke nha mang\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        if (scanf("%d", &chon) != 1) {
            chon = -1;
        }
        xoaBoDem();

        switch (chon) {
            case 1: themLienHe(ds, &n); break;
            case 2: suaLienHe(ds, n); break;
            case 3: xoaTheoSDT(ds, &n); break;
            case 4: timKiem(ds, n); break;
            case 5: sapXep(ds, n); break;
            case 6: hienThiTatCa(ds, n); break;
            case 7: hienThiTheoNhom(ds, n); break;
            case 8: hienThiYeuThich(ds, n); break;
            case 9: thongKeNhaMang(ds, n); break;
            case 0: printf("Tam biet!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);

    return 0;
}
