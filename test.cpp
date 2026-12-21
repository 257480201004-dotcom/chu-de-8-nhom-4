#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <cstdlib>
using namespace std;

const int    SO_KHACH_GIAM_GIA = 10;   // tu 10 khach tro len
const double TI_LE_GIAM        = 0.05; // giam 5%

/* ====================== 1. TIEN ICH NHAP / XUAT ====================== */

// Doc ca dong bang getline roi moi chuyen doi -> khong bi treo / lap vo han
string docDong() {
    string s;
    if (!getline(cin, s)) {                       // het du lieu (Ctrl+D / Ctrl+Z)
        cout << "\nKet thuc du lieu nhap. Thoat chuong trinh.\n";
        exit(0);
    }
    return s;
}

bool laTrong(const string& s) {
    return s.find_first_not_of(" \t\r\n") == string::npos;
}

string docChuoi(const string& nhac) {
    while (true) {
        cout << nhac << ": ";
        string s = docDong();
        if (laTrong(s)) { cout << "Loi: khong duoc de trong.\n"; continue; }
        return s;
    }
}

int docSoNguyen(const string& nhac, int mn, int mx) {
    while (true) {
        cout << nhac << " [" << mn << "-" << mx << "]: ";
        string s = docDong();
        if (laTrong(s)) { cout << "Loi: khong duoc de trong.\n"; continue; }
        istringstream iss(s);
        int v;
        char thua;
        if (!(iss >> v) || (iss >> thua)) {       // khong phai so, hoac con ky tu thua
            cout << "Loi: vui long nhap mot so nguyen.\n";
            continue;
        }
        if (v < mn || v > mx) {
            cout << "Loi: so phai nam trong khoang " << mn << " den " << mx << ".\n";
            continue;
        }
        return v;
    }
}

double docSoThuc(const string& nhac, double mn, double mx) {
    while (true) {
        cout << nhac << ": ";
        string s = docDong();
        if (laTrong(s)) { cout << "Loi: khong duoc de trong.\n"; continue; }
        istringstream iss(s);
        double v;
        char thua;
        if (!(iss >> v) || (iss >> thua)) {
            cout << "Loi: vui long nhap mot so.\n";
            continue;
        }
        if (v < mn || v > mx) {
            cout << "Loi: gia tri phai tu " << mn << " den " << mx << ".\n";
            continue;
        }
        return v;
    }
}

string docSoDienThoai() {
    while (true) {
        string s = docChuoi("So dien thoai (9-11 chu so)");
        bool ok = (s.size() >= 9 && s.size() <= 11);
        for (size_t i = 0; ok && i < s.size(); i++)
            if (s[i] < '0' || s[i] > '9') ok = false;
        if (ok) return s;
        cout << "Loi: so dien thoai chi gom 9-11 chu so.\n";
    }
}

// 1500000 -> "1.500.000 VND"
string tien(double v) {
    string s = to_string((long long)llround(v));
    string r;
    int dem = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        r.insert(r.begin(), s[i]);
        if (++dem % 3 == 0 && i > 0) r.insert(r.begin(), '.');
    }
    return r + " VND";
}

string thut(int capDo) { return string(capDo * 4, ' '); }

/* ====================== 2. CAC LOP ====================== */

// ---- Lop co so truu tuong ----
class ThanhPhanTour {
protected:
    string ten;
public:
    ThanhPhanTour(const string& t) : ten(t) {}
    virtual ~ThanhPhanTour() {}

    const string& getTen() const { return ten; }

    virtual double tinhGia() const = 0;            // gia cho 1 khach
    virtual int    thoiLuong() const = 0;          // so dem
    virtual void   moTa(int capDo = 0) const = 0;  // in mo ta (thut theo cap)

    virtual bool laGoi() const { return false; }
    // Co chua (hoac chinh la) thanh phan x khong? -> dung de chan vong lap
    virtual bool chua(const ThanhPhanTour* x) const { return this == x; }
};

// ---- DichVu ----
class DichVu : public ThanhPhanTour {
protected:
    double gia;
public:
    DichVu(const string& t, double g) : ThanhPhanTour(t), gia(g) {}
    double tinhGia() const override { return gia; }
    int thoiLuong() const override { return 0; }   // ve: dien ra trong ngay
};

// ---- DichVuVanChuyen ----
class DichVuVanChuyen : public DichVu {
protected:
    string diemDi, diemDen;
public:
    DichVuVanChuyen(const string& t, double g, const string& di, const string& den)
        : DichVu(t, g), diemDi(di), diemDen(den) {}
};

// ---- VeMayBay ----
class VeMayBay : public DichVuVanChuyen {
    string hangBay;
public:
    VeMayBay(const string& t, double g, const string& di, const string& den, const string& hang)
        : DichVuVanChuyen(t, g, di, den), hangBay(hang) {}
    void moTa(int capDo = 0) const override {
        cout << thut(capDo) << "- [Ve may bay] " << ten << ": " << diemDi << " -> " << diemDen
             << ", hang " << hangBay << ", " << tien(gia) << "\n";
    }
};

// ---- KhachSan: gia = gia/dem * so dem ----
class KhachSan : public DichVu {
    string thanhPho;
    int soDem;
public:
    KhachSan(const string& t, double giaDem, int dem, const string& tp)
        : DichVu(t, giaDem), thanhPho(tp), soDem(dem) {}
    double tinhGia() const override { return gia * soDem; }
    int thoiLuong() const override { return soDem; }
    void moTa(int capDo = 0) const override {
        cout << thut(capDo) << "- [Khach san] " << ten << " (" << thanhPho << "): "
             << soDem << " dem x " << tien(gia) << " = " << tien(tinhGia()) << "\n";
    }
};

// ---- VeThamQuan ----
class VeThamQuan : public DichVu {
    string diaDiem;
public:
    VeThamQuan(const string& t, double g, const string& dd)
        : DichVu(t, g), diaDiem(dd) {}
    void moTa(int capDo = 0) const override {
        cout << thut(capDo) << "- [Ve tham quan] " << ten << ": tai " << diaDiem
             << ", " << tien(gia) << "\n";
    }
};

// ---- GoiTour (Composite) ----
class GoiTour : public ThanhPhanTour {
    vector<unique_ptr<ThanhPhanTour>> con;
public:
    GoiTour(const string& t) : ThanhPhanTour(t) {}

    bool laGoi() const override { return true; }
    size_t soCon() const { return con.size(); }

    // Goi so huu cac thanh phan con (unique_ptr)
    void them(unique_ptr<ThanhPhanTour> c) { con.push_back(move(c)); }

    // De quy: tong gia cac thanh phan con (KHONG giam gia o day)
    double tinhGia() const override {
        double tong = 0;
        for (size_t i = 0; i < con.size(); i++) tong += con[i]->tinhGia();
        return tong;
    }
    int thoiLuong() const override {
        int tong = 0;
        for (size_t i = 0; i < con.size(); i++) tong += con[i]->thoiLuong();
        return tong;
    }
    void moTa(int capDo = 0) const override {
        cout << thut(capDo) << "+ [Goi tour] " << ten << "  (gia/khach: " << tien(tinhGia())
             << ", " << thoiLuong() << " dem)\n";
        if (con.empty()) cout << thut(capDo + 1) << "(goi rong)\n";
        for (size_t i = 0; i < con.size(); i++) con[i]->moTa(capDo + 1);
    }
    bool chua(const ThanhPhanTour* x) const override {
        if (this == x) return true;
        for (size_t i = 0; i < con.size(); i++)
            if (con[i]->chua(x)) return true;
        return false;
    }
};

// ---- ThanhPhanFactory ----
class ThanhPhanFactory {
public:
    static unique_ptr<ThanhPhanTour> taoVeMayBay(const string& ten, double gia,
            const string& di, const string& den, const string& hang) {
        return unique_ptr<ThanhPhanTour>(new VeMayBay(ten, gia, di, den, hang));
    }
    static unique_ptr<ThanhPhanTour> taoKhachSan(const string& ten, double giaDem,
            int soDem, const string& thanhPho) {
        return unique_ptr<ThanhPhanTour>(new KhachSan(ten, giaDem, soDem, thanhPho));
    }
    static unique_ptr<ThanhPhanTour> taoVeThamQuan(const string& ten, double gia,
            const string& diaDiem) {
        return unique_ptr<ThanhPhanTour>(new VeThamQuan(ten, gia, diaDiem));
    }
    static unique_ptr<ThanhPhanTour> taoGoiTour(const string& ten) {
        return unique_ptr<ThanhPhanTour>(new GoiTour(ten));
    }
};

// ---- KhachHang, HopDongTour ----
struct KhachHang {
    string ten;
    string sdt;
};

struct KetQuaGia {
    double donGia;    // gia / khach
    double tamTinh;   // donGia * soKhach
    double giamGia;   // giam gia nhom
    double tong;      // phai tra
};

struct HopDongTour {
    int ma;
    KhachHang kh;
    const ThanhPhanTour* tour;   // tour do QuanLyTour so huu
    int soKhach;
    KetQuaGia gia;
};

/* ====================== 3. QUAN LY TOUR ====================== */

class QuanLyTour {
    vector<unique_ptr<ThanhPhanTour>> ds;   // cac thanh phan o cap cao nhat
    vector<HopDongTour> hopDong;

    // Giam gia nhom chi ap dung o muc goi duoc chon (khong lap o la / goi con)
    static KetQuaGia tinhTien(const ThanhPhanTour& goi, int soKhach) {
        KetQuaGia kq;
        kq.donGia  = goi.tinhGia();
        kq.tamTinh = kq.donGia * soKhach;
        kq.giamGia = (soKhach >= SO_KHACH_GIAM_GIA) ? kq.tamTinh * TI_LE_GIAM : 0;
        kq.tong    = kq.tamTinh - kq.giamGia;
        return kq;
    }

    // Hien danh sach danh so, nguoi dung chon; tra ve chi so trong ds, -1 neu huy / khong co
    int chon(bool chiGoi, const string& tieuDe) const {
        vector<int> idx;
        cout << "\n--- " << tieuDe << " ---\n";
        for (size_t i = 0; i < ds.size(); i++) {
            if (chiGoi && !ds[i]->laGoi()) continue;
            idx.push_back((int)i);
            cout << " " << idx.size() << ". " << (ds[i]->laGoi() ? "[Goi] " : "")
                 << ds[i]->getTen() << "\n";
        }
        if (idx.empty()) {
            cout << (chiGoi ? "Chua co goi tour nao. Hay tao goi tour truoc.\n"
                            : "Chua co thanh phan nao.\n");
            return -1;
        }
        cout << " 0. Huy\n";
        int c = docSoNguyen("Chon", 0, (int)idx.size());
        return c == 0 ? -1 : idx[c - 1];
    }

    static void inHopDong(const HopDongTour& hd) {
        cout << "\n=========== HOP DONG TOUR #" << hd.ma << " ===========\n";
        cout << "Khach hang : " << hd.kh.ten << "\n";
        cout << "Dien thoai : " << hd.kh.sdt << "\n";
        cout << "Tour       : " << hd.tour->getTen() << " (" << hd.tour->thoiLuong() << " dem)\n";
        cout << "Cau truc tour:\n";
        hd.tour->moTa(1);
        cout << "So khach   : " << hd.soKhach << "\n";
        cout << "Don gia/khach : " << tien(hd.gia.donGia) << "\n";
        cout << "Tam tinh   : " << tien(hd.gia.tamTinh) << "\n";
        cout << "Giam gia nhom : " << tien(hd.gia.giamGia)
             << (hd.gia.giamGia > 0 ? " (5% tu 10 khach)" : "") << "\n";
        cout << "TONG THANH TOAN: " << tien(hd.gia.tong) << "\n";
        cout << "=========================================\n";
    }

public:
    // ---------- Moi lua chon trong menu la 1 ham rieng ----------

    void taoDichVu() {
        cout << "\n--- TAO DICH VU ---\n";
        cout << "1. Ve may bay\n2. Khach san\n3. Ve tham quan\n0. Huy\n";
        int c = docSoNguyen("Chon loai dich vu", 0, 3);
        if (c == 0) return;

        string ten = docChuoi("Ten dich vu");
        if (c == 1) {
            string di   = docChuoi("Diem di");
            string den  = docChuoi("Diem den");
            string hang = docChuoi("Hang bay");
            double gia  = docSoThuc("Gia ve / khach (VND)", 0, 1e12);
            ds.push_back(ThanhPhanFactory::taoVeMayBay(ten, gia, di, den, hang));
        } else if (c == 2) {
            string tp   = docChuoi("Thanh pho");
            double gia  = docSoThuc("Gia / dem / khach (VND)", 0, 1e12);
            int soDem   = docSoNguyen("So dem", 1, 365);
            ds.push_back(ThanhPhanFactory::taoKhachSan(ten, gia, soDem, tp));
        } else {
            string dd   = docChuoi("Dia diem tham quan");
            double gia  = docSoThuc("Gia ve / khach (VND)", 0, 1e12);
            ds.push_back(ThanhPhanFactory::taoVeThamQuan(ten, gia, dd));
        }
        cout << "Da tao dich vu '" << ten << "'.\n";
    }

    void taoGoiTour() {
        cout << "\n--- TAO GOI TOUR ---\n";
        string ten = docChuoi("Ten goi tour");
        ds.push_back(ThanhPhanFactory::taoGoiTour(ten));
        cout << "Da tao goi tour '" << ten << "' (hien dang rong).\n";
    }

    void themThanhPhan() {
        int g = chon(true, "CHON GOI DE THEM VAO");
        if (g < 0) return;
        int c = chon(false, "CHON THANH PHAN CAN THEM");
        if (c < 0) return;

        GoiTour* goi = dynamic_cast<GoiTour*>(ds[g].get());
        if (c == g) {                                   // chan tour chua chinh no
            cout << "Loi: mot goi tour khong the chua chinh no.\n";
            return;
        }
        if (ds[c]->chua(goi)) {                         // chan vong lap gian tiep
            cout << "Loi: them nhu vay se tao vong lap.\n";
            return;
        }
        string tenCon = ds[c]->getTen();
        goi->them(move(ds[c]));                         // chuyen quyen so huu vao goi
        ds.erase(ds.begin() + c);                       // khoi danh sach cap cao nhat
        cout << "Da them '" << tenCon << "' vao goi '" << goi->getTen() << "'.\n";
    }

    void inCauTruc() const {
        int g = chon(true, "CHON GOI DE IN CAU TRUC");
        if (g < 0) return;
        cout << "\n";
        ds[g]->moTa();
    }

    void tinhGiaTheoSoKhach() const {
        int g = chon(true, "CHON GOI DE TINH GIA");
        if (g < 0) return;
        const GoiTour* goi = dynamic_cast<const GoiTour*>(ds[g].get());
        if (goi->soCon() == 0) {
            cout << "Loi nghiep vu: goi '" << goi->getTen() << "' dang rong, chua the tinh gia.\n";
            return;
        }
        int soKhach = docSoNguyen("So khach", 1, 10000);
        KetQuaGia kq = tinhTien(*goi, soKhach);
        cout << "\nGoi '" << goi->getTen() << "' - " << goi->thoiLuong() << " dem\n";
        cout << "Don gia / khach : " << tien(kq.donGia) << "\n";
        cout << "Tam tinh (" << soKhach << " khach): " << tien(kq.tamTinh) << "\n";
        cout << "Giam gia nhom   : " << tien(kq.giamGia) << "\n";
        cout << "TONG            : " << tien(kq.tong) << "\n";
    }

    void lapHopDong() {
        int g = chon(true, "CHON GOI TOUR CHO HOP DONG");
        if (g < 0) return;
        const GoiTour* goi = dynamic_cast<const GoiTour*>(ds[g].get());
        if (goi->soCon() == 0) {
            cout << "Loi nghiep vu: goi '" << goi->getTen() << "' dang rong, khong the lap hop dong.\n";
            return;
        }
        HopDongTour hd;
        hd.kh.ten  = docChuoi("Ten khach hang");
        hd.kh.sdt  = docSoDienThoai();
        hd.soKhach = docSoNguyen("So khach", 1, 10000);
        hd.tour    = goi;
        hd.gia     = tinhTien(*goi, hd.soKhach);
        hd.ma      = (int)hopDong.size() + 1;
        hopDong.push_back(hd);
        inHopDong(hd);
    }
};

/* ====================== 4. MAIN: MENU LAP ====================== */

void inMenu() {
    cout << "\n========== QUAN LY TOUR DU LICH ==========\n"
         << "1. Tao dich vu\n"
         << "2. Tao goi tour\n"
         << "3. Them thanh phan vao goi\n"
         << "4. In cau truc goi dang cay\n"
         << "5. Tinh gia theo so khach\n"
         << "6. Lap hop dong\n"
         << "0. Thoat\n"
         << "==========================================\n";
}

int main() {
    QuanLyTour ql;
    int chon;
    do {
        inMenu();
        chon = docSoNguyen("Nhap lua chon", 0, 6);
        switch (chon) {
        case 1: ql.taoDichVu();           break;
        case 2: ql.taoGoiTour();          break;
        case 3: ql.themThanhPhan();       break;
        case 4: ql.inCauTruc();           break;
        case 5: ql.tinhGiaTheoSoKhach();  break;
        case 6: ql.lapHopDong();          break;
        case 0: cout << "Tam biet!\n";    break;
        }
    } while (chon != 0);
    return 0;   // unique_ptr tu giai phong toan bo cay tour
}

