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
