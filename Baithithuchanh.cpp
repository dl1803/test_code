#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Ngay {
    int ngay, thang, nam;
};

class CVatLieu {
protected:
    string ten, donvitinh;
    int soluong;
    double dongia;
public:
    CVatLieu();
    virtual ~CVatLieu();
    virtual void nhap();
    virtual void xuat();
    virtual double tinhtien() = 0;
};

class CVLCoBan : public CVatLieu {
    double phuphi;
public:
    void nhap() override;
    void xuat() override;
    double tinhtien() override;
};

class CVLKetCau : public CVatLieu {
public:
    void nhap() override;
    void xuat() override;
    double tinhtien() override;
};

class CVLHoanThien : public CVatLieu {
    double phidonggoi;
public:
    void nhap() override;
    void xuat() override;
    double tinhtien() override;
};

class CNhanVien {
    string hoten;
    int socong;
public:
    void nhap();
    void xuat();
    int tinhluong();
};

class CHoaDon {
    string sohd;
    Ngay ngay;
    CVatLieu** dsvl;
    int slvl;
    CNhanVien* dsnv;
    int slnv;
public:
    CHoaDon();
    ~CHoaDon();
    void nhap();
    void xuat();
    double tongtien();
    Ngay getNgay();
};

class CNhaCungCap {
    CHoaDon hd;
public:
    void nhap();
    void xuat();
    double tongtien();
    Ngay getNgay();
};

class CCongTy {
    CNhaCungCap* dsncc;
    int slncc;
public:
    CCongTy();
    ~CCongTy();
    void nhap();
    void thongkeTheoThang(int thang,int nam);
};


int main() {
    CCongTy ct;
    ct.nhap();
    int thang, nam;
    cout << "Nhap thang , nam can thong ke: ";
    cin >> thang>>nam;
    ct.thongkeTheoThang(thang,nam);
    return 0;
}


CVatLieu::CVatLieu() : ten(""), donvitinh(""), soluong(0), dongia(0) {}
CVatLieu::~CVatLieu() {}
void CVatLieu::nhap() {
    cin.ignore();
    cout << "Ten vat lieu: "; getline(cin, ten);
    cout << "Don vi tinh: "; getline(cin, donvitinh);
    cout << "So luong: "; cin >> soluong;
    cout << "Don gia: "; cin >> dongia;
}
void CVatLieu::xuat() {
    cout << "Ten: " << ten << ", Don vi: " << donvitinh << ", SL: " << soluong << ", Don gia: " << dongia;
}

void CVLCoBan::nhap() {
    CVatLieu::nhap();
    cout << "Phu phi (%): "; cin >> phuphi;
}
void CVLCoBan::xuat() {
    CVatLieu::xuat();
    cout << fixed << setprecision(0);
    cout << ", Phu phi: " << phuphi << "%\n";
    cout << "Tien: " << tinhtien() << endl;
}

double CVLCoBan::tinhtien() {
    return soluong * dongia + soluong * dongia * phuphi / 100;
}

void CVLKetCau::nhap() {
    CVatLieu::nhap();
}
void CVLKetCau::xuat() {
    CVatLieu::xuat();
    cout << fixed << setprecision(0);
    cout << "\nTien: " << tinhtien() << endl;
}
double CVLKetCau::tinhtien() {
    return soluong * dongia;
}

void CVLHoanThien::nhap() {
    CVatLieu::nhap();
    cout << "Phi dong goi: "; cin >> phidonggoi;
}
void CVLHoanThien::xuat() {
    CVatLieu::xuat();
    cout << fixed << setprecision(0);
    cout << ", Phi dong goi: " << phidonggoi << "\n";
    cout << "Tien: " << tinhtien() << endl;
}
double CVLHoanThien::tinhtien() {
    return soluong * dongia + phidonggoi;
}

void CNhanVien::nhap() {
    cin.ignore();
    cout << "Ho ten NV: "; getline(cin, hoten);
    cout << "So cong: "; cin >> socong;
}
void CNhanVien::xuat() {
    cout << fixed << setprecision(0);
    cout << "Ho ten: " << hoten << ", So cong: " << socong << ", Luong: " << tinhluong() <<" VND"<< endl;
}
int CNhanVien::tinhluong() {
    return socong * 50000;
}

CHoaDon::CHoaDon() : dsvl(nullptr), slvl(0), dsnv(nullptr), slnv(0) {}
CHoaDon::~CHoaDon() {
    for (int i = 0; i < slvl; i++) delete dsvl[i];
    delete[] dsvl;
    delete[] dsnv;
}
void CHoaDon::nhap() {
    cin.ignore();
    cout << "So hoa don: "; getline(cin, sohd);
    cout << "Nhap ngay (ngay/thang/nam): "; cin >> ngay.ngay >> ngay.thang >> ngay.nam;
    cout << "Nhap so vat lieu: "; cin >> slvl;
    dsvl = new CVatLieu*[slvl];
    for (int i = 0; i < slvl; i++) {
        int loai;
        cout << "Loai vat lieu (1-Co ban, 2-Ket cau, 3-Hoan thien): ";
        cin >> loai;
        if (loai == 1) dsvl[i] = new CVLCoBan();
        else if (loai == 2) dsvl[i] = new CVLKetCau();
        else dsvl[i] = new CVLHoanThien();
        dsvl[i]->nhap();
    }
    cout << "Nhap so NV boc vac: "; cin >> slnv;
    dsnv = new CNhanVien[slnv];
    for (int i = 0; i < slnv; i++) {
        cout << "Nhan vien thu " << i+1 << ":\n";
        dsnv[i].nhap();
    }
}
void CHoaDon::xuat() {
    cout << "\nHoa don: " << sohd << ", Ngay: " << ngay.ngay << "/" << ngay.thang << "/" << ngay.nam << "\n";
    cout << "--- Danh sach vat lieu ---\n";
    for (int i = 0; i < slvl; i++) {
        dsvl[i]->xuat();
    }
    cout << "--- Danh sach NV boc vac ---\n";
    for (int i = 0; i < slnv; i++) {
        dsnv[i].xuat();
    }
    cout << "Tong tien hoa don: " << tongtien() << " VND\n";
}
double CHoaDon::tongtien() {
    double tong = 0;
    for (int i = 0; i < slvl; i++) tong += dsvl[i]->tinhtien();
    for (int i = 0; i < slnv; i++) tong += dsnv[i].tinhluong();
    return tong;
}
Ngay CHoaDon::getNgay() { return ngay; }


void CNhaCungCap::nhap() {
    hd.nhap();
}
void CNhaCungCap::xuat() {
    hd.xuat();
}
double CNhaCungCap::tongtien() {
    return hd.tongtien();
}
Ngay CNhaCungCap::getNgay() {
    return hd.getNgay();
}

CCongTy::CCongTy() : dsncc(nullptr), slncc(0) {}
CCongTy::~CCongTy() { delete[] dsncc; }
void CCongTy::nhap() {
    cout << "Nhap so nha cung cap: "; cin >> slncc;
    dsncc = new CNhaCungCap[slncc];
    for (int i = 0; i < slncc; i++) {
        cout << "\nNhap nha thu " << i+1 << " ===\n";
        dsncc[i].nhap();
    }
}

void CCongTy::thongkeTheoThang(int thang,int nam) {
    double tong = 0;
    cout << "\nCac hoa don trong thang " << thang << " ===\n";
    for (int i = 0; i < slncc; i++) {
        if (dsncc[i].getNgay().thang == thang && dsncc[i].getNgay().nam == nam) {
            cout << "\n--- Nha cung cap thu " << i + 1 << " ---\n";
            dsncc[i].xuat(); 
            tong += dsncc[i].tongtien();
        } else {
            cout << "\nNha cung cap thu " << i + 1 << " khong co hoa don trong thang " << thang << "\n";
        }
    }
    cout << fixed << setprecision(0);
    cout << "\nTong chi phi trong thang " << thang << ": " << tong << " VND\n";
}
