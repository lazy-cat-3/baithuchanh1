#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;
string chuan_hoa_loai_xe(string loai) {
    for (size_t i = 0; i < loai.length(); ++i) {
        loai[i] = tolower(static_cast<unsigned char>(loai[i]));
    }
    if (loai == "car") return "Car";
    if (loai == "motorcycle") return "Motorcycle";
    if (loai == "bicycle") return "Bicycle";
    return ""; 
}
class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi_do;
    bool dang_do;

public:
    phuong_tien() : ma_xe(0), loai_xe(""), gio_vao(0), tg_do(0), phi_do(0.0), dang_do(false) {}

    phuong_tien(int ma, string loai, int gio, int tg)
        : ma_xe(ma), loai_xe(chuan_hoa_loai_xe(loai)), gio_vao(gio), tg_do(tg), phi_do(0.0), dang_do(true) {
        tinh_phi_do();
    }

    int lay_ma_xe() const { return ma_xe; }
    string lay_loai_xe() const { return loai_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }
    double tinh_phi() const { return phi_do; }
    bool co_dang_do() const { return dang_do; }

    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_loai_xe(string loai) { loai_xe = chuan_hoa_loai_xe(loai); }
    void dat_gio_vao(int gio) { gio_vao = gio; }
    void dat_tg_do(int tg) { tg_do = tg; }
    void dat_trang_thai(bool tt) { dang_do = tt; }

    void tinh_phi_do() {
        double don_gia = 0.0;
        if (loai_xe == "Car") don_gia = 6.0;
        else if (loai_xe == "Motorcycle") don_gia = 4.0;
        else if (loai_xe == "Bicycle") don_gia = 2.0;

        phi_do = 0.0;
        for (int i = 0; i < tg_do; ++i) {
            int gio_hien_tai = gio_vao + i;
            if (i < 2) {
                bool cao_diem = (gio_hien_tai >= 6 && gio_hien_tai < 10) ||
                                (gio_hien_tai >= 15 && gio_hien_tai < 19);
                if (cao_diem) phi_do += don_gia * 1.3;  
                else phi_do += don_gia * 0.95;          
            } else {
                phi_do += don_gia * 0.9;                
            }
        }
    }

    void hien_thi() const {
        cout << "  - Ma xe: " << ma_xe
             << " | Loai: " << loai_xe
             << " | Gio vao: " << gio_vao << "h"
             << " | Thoi luong: " << tg_do << "h"
             << " | Phi: $" << fixed << setprecision(2) << phi_do << "\n";
    }
};
class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    phuong_tien pt1, pt2, pt3;
    bool co1, co2, co3;

public:
    bai_xe() : ma_bai(0), kich_thuoc('S'), co1(false), co2(false), co3(false) {}

    bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(toupper(static_cast<unsigned char>(kt))),
                              co1(false), co2(false), co3(false) {}

    int lay_ma() const { return ma_bai; }
    char lay_kich_thuoc() const { return kich_thuoc; }
    int lay_suc_chua() const {
        return (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
    }
    int lay_so_xe() const {
        return (co1 ? 1 : 0) + (co2 ? 1 : 0) + (co3 ? 1 : 0);
    }

    bool them(const phuong_tien& v) {
        int cap = lay_suc_chua();
        if (cap >= 1 && !co1) { pt1 = v; co1 = true; return true; }
        if (cap >= 2 && !co2) { pt2 = v; co2 = true; return true; }
        if (cap >= 3 && !co3) { pt3 = v; co3 = true; return true; }
        return false;
    }

    bool xoa(int ma_xe) {
        if (co1 && pt1.lay_ma_xe() == ma_xe) {
            if (co2) {
                pt1 = pt2;
                if (co3) { pt2 = pt3; co3 = false; }
                else co2 = false;
            } else co1 = false;
            return true;
        }
        if (co2 && pt2.lay_ma_xe() == ma_xe) {
            if (co3) { pt2 = pt3; co3 = false; }
            else co2 = false;
            return true;
        }
        if (co3 && pt3.lay_ma_xe() == ma_xe) {
            co3 = false;
            return true;
        }
        return false;
    }

    bool chua(int ma_xe) const {
        if (co1 && pt1.lay_ma_xe() == ma_xe) return true;
        if (co2 && pt2.lay_ma_xe() == ma_xe) return true;
        if (co3 && pt3.lay_ma_xe() == ma_xe) return true;
        return false;
    }

    void hien_thi_tong_quan() const {
        cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
             << lay_so_xe() << "/" << lay_suc_chua() << " xe\n";
    }

    void hien_thi() const {
        hien_thi_tong_quan();
        if (lay_so_xe() == 0) {
            cout << "  (Bai dang trong)\n";
            return;
        }
        if (co1) pt1.hien_thi();
        if (co2) pt2.hien_thi();
        if (co3) pt3.hien_thi();
    }

    bool co_loai(string loai, int& dem, double& tong) const {
        dem = 0; tong = 0.0;
        if (co1 && pt1.lay_loai_xe() == loai) { ++dem; tong += pt1.tinh_phi(); }
        if (co2 && pt2.lay_loai_xe() == loai) { ++dem; tong += pt2.tinh_phi(); }
        if (co3 && pt3.lay_loai_xe() == loai) { ++dem; tong += pt3.tinh_phi(); }
        return dem > 0;
    }

    void liet_ke_theo_loai(string loai) const {
        if (co1 && pt1.lay_loai_xe() == loai) {
            cout << " [Bai " << ma_bai << "]";
            pt1.hien_thi();
        }
        if (co2 && pt2.lay_loai_xe() == loai) {
            cout << " [Bai " << ma_bai << "]";
            pt2.hien_thi();
        }
        if (co3 && pt3.lay_loai_xe() == loai) {
            cout << " [Bai " << ma_bai << "]";
            pt3.hien_thi();
        }
    }
};
class SystemInterface {
private:
    bai_xe bai1, bai2, bai3;
    bool co1, co2, co3;

    bool trung_ma_bai(int ma) const {
        if (co1 && bai1.lay_ma() == ma) return true;
        if (co2 && bai2.lay_ma() == ma) return true;
        if (co3 && bai3.lay_ma() == ma) return true;
        return false;
    }

    bool trung_ma_xe(int ma) const {
        if (co1 && bai1.chua(ma)) return true;
        if (co2 && bai2.chua(ma)) return true;
        if (co3 && bai3.chua(ma)) return true;
        return false;
    }

    void in_bao_cao_bai(const bai_xe& b) const {
        int dCar = 0, dMoto = 0, dBike = 0;
        double tCar = 0.0, tMoto = 0.0, tBike = 0.0;
        b.co_loai("Car", dCar, tCar);
        b.co_loai("Motorcycle", dMoto, tMoto);
        b.co_loai("Bicycle", dBike, tBike);

        cout << "Bai " << b.lay_ma() << " [" << b.lay_kich_thuoc() << "]:\n";
        cout << fixed << setprecision(2);
        cout << "  - Car       : " << (dCar > 0 ? "$" + to_string(tCar / dCar).substr(0, to_string(tCar / dCar).find('.') + 3) : "Chua co xe") << " (" << dCar << " xe)\n";
        cout << "  - Motorcycle: " << (dMoto > 0 ? "$" + to_string(tMoto / dMoto).substr(0, to_string(tMoto / dMoto).find('.') + 3) : "Chua co xe") << " (" << dMoto << " xe)\n";
        cout << "  - Bicycle   : " << (dBike > 0 ? "$" + to_string(tBike / dBike).substr(0, to_string(tBike / dBike).find('.') + 3) : "Chua co xe") << " (" << dBike << " xe)\n";
    }

public:
    SystemInterface() : co1(false), co2(false), co3(false) {}

    void runMenu() {
        int chon;
        while (true) {
            cout << "\n===== QUAN LY BAI DO XE =====\n";
            cout << "1. Tao bai do\n";
            cout << "2. Them xe\n";
            cout << "3. Xoa bai do\n";
            cout << "4. Lay xe ra\n";
            cout << "5. Hien thi tat ca bai do\n";
            cout << "6. Hien thi xe theo bai\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Bao cao phi trung binh\n";
            cout << "9. Thoat\n";
            cout << "Chon: ";
            cin >> chon;

            if (chon == 1) {
                if (co1 && co2 && co3) {
                    cout << "He thong da dat toi da 3 bai do xe!\n";
                    continue;
                }
                int ma;
                char kt;
                cout << "Nhap ma bai do: ";
                cin >> ma;
                if (trung_ma_bai(ma)) {
                    cout << "Ma bai do da ton tai!\n";
                    continue;
                }
                cout << "Nhap kich thuoc (S/M/L): ";
                cin >> kt;
                kt = toupper(static_cast<unsigned char>(kt));
                if (kt != 'S' && kt != 'M' && kt != 'L') {
                    cout << "Kich thuoc khong hop le! Chi nhan S, M hoac L.\n";
                    continue;
                }

                bai_xe moi(ma, kt);
                if (!co1) { bai1 = moi; co1 = true; }
                else if (!co2) { bai2 = moi; co2 = true; }
                else if (!co3) { bai3 = moi; co3 = true; }
                cout << "Tao bai do thanh cong!\n";
            }
            else if (chon == 2) {
                if (!co1 && !co2 && !co3) {
                    cout << "Chua co bai do xe nao. Vui long tao bai truoc!\n";
                    continue;
                }
                int ma_xe, gio_vao, tg_do;
                string loai_nhap;
                cout << "Nhap ma xe: ";
                cin >> ma_xe;
                if (trung_ma_xe(ma_xe)) {
                    cout << "Ma xe da ton tai trong he thong!\n";
                    continue;
                }
                cout << "Nhap loai xe (Car/Motorcycle/Bicycle): ";
                cin >> loai_nhap;
                string loai = chuan_hoa_loai_xe(loai_nhap);
                if (loai == "") {
                    cout << "Loai xe khong hop le!\n";
                    continue;
                }
                cout << "Nhap gio vao (0-23): ";
                cin >> gio_vao;
                if (gio_vao < 0 || gio_vao > 23) {
                    cout << "Gio vao phai tu 0 den 23!\n";
                    continue;
                }
                cout << "Nhap so gio do du kien (1-23): ";
                cin >> tg_do;
                if (tg_do < 1 || tg_do > 23 || gio_vao + tg_do > 24) {
                    cout << "Thoi gian do khong hop le (phai dam bao trong cung 1 ngay)!\n";
                    continue;
                }

                phuong_tien xe(ma_xe, loai, gio_vao, tg_do);
                bool da_them = false;
                int bai_duoc_xep = -1;

                if (co1 && bai1.them(xe)) { da_them = true; bai_duoc_xep = bai1.lay_ma(); }
                else if (co2 && bai2.them(xe)) { da_them = true; bai_duoc_xep = bai2.lay_ma(); }
                else if (co3 && bai3.them(xe)) { da_them = true; bai_duoc_xep = bai3.lay_ma(); }

                if (da_them) {
                    cout << "Them xe thanh cong vao bai " << bai_duoc_xep
                         << "! Phi du kien: $" << fixed << setprecision(2) << xe.tinh_phi() << "\n";
                } else {
                    cout << "Tat ca cac bai do deu da day!\n";
                }
            }
            else if (chon == 3) {
                int ma;
                cout << "Nhap ma bai do can xoa: ";
                cin >> ma;
                bool da_xoa = false;
                if (co1 && bai1.lay_ma() == ma) { co1 = false; da_xoa = true; }
                else if (co2 && bai2.lay_ma() == ma) { co2 = false; da_xoa = true; }
                else if (co3 && bai3.lay_ma() == ma) { co3 = false; da_xoa = true; }

                if (da_xoa) cout << "Da xoa bai do " << ma << "!\n";
                else cout << "Khong tim thay bai do co ma " << ma << "!\n";
            }
            else if (chon == 4) {
                int ma_xe;
                cout << "Nhap ma xe can lay ra: ";
                cin >> ma_xe;
                bool da_xoa = false;
                if (co1 && bai1.xoa(ma_xe)) da_xoa = true;
                else if (co2 && bai2.xoa(ma_xe)) da_xoa = true;
                else if (co3 && bai3.xoa(ma_xe)) da_xoa = true;

                if (da_xoa) cout << "Da lay xe " << ma_xe << " ra khoi bai!\n";
                else cout << "Khong tim thay xe co ma " << ma_xe << "!\n";
            }
            else if (chon == 5) {
                if (!co1 && !co2 && !co3) {
                    cout << "Chua co bai do xe nao!\n";
                } else {
                    cout << "\n--- DANH SACH TAT CA BAI DO ---\n";
                    if (co1) bai1.hien_thi_tong_quan();
                    if (co2) bai2.hien_thi_tong_quan();
                    if (co3) bai3.hien_thi_tong_quan();
                }
            }
            else if (chon == 6) {
                int ma;
                cout << "Nhap ma bai do: ";
                cin >> ma;
                if (co1 && bai1.lay_ma() == ma) bai1.hien_thi();
                else if (co2 && bai2.lay_ma() == ma) bai2.hien_thi();
                else if (co3 && bai3.lay_ma() == ma) bai3.hien_thi();
                else cout << "Khong tim thay bai do co ma " << ma << "!\n";
            }
            else if (chon == 7) {
                string loai_nhap;
                cout << "Nhap loai xe (Car/Motorcycle/Bicycle): ";
                cin >> loai_nhap;
                string loai = chuan_hoa_loai_xe(loai_nhap);
                if (loai == "") {
                    cout << "Loai xe khong hop le!\n";
                    continue;
                }
                int d = 0, tong_dem = 0;
                double t = 0.0;
                cout << "\n--- DANH SACH XE LOAI " << loai << " ---\n";
                if (co1 && bai1.co_loai(loai, d, t)) { bai1.liet_ke_theo_loai(loai); tong_dem += d; }
                if (co2 && bai2.co_loai(loai, d, t)) { bai2.liet_ke_theo_loai(loai); tong_dem += d; }
                if (co3 && bai3.co_loai(loai, d, t)) { bai3.liet_ke_theo_loai(loai); tong_dem += d; }
                if (tong_dem == 0) cout << "Khong co xe loai " << loai << " nao trong he thong.\n";
            }
            else if (chon == 8) {
                if (!co1 && !co2 && !co3) {
                    cout << "Chua co du lieu bai do de bao cao!\n";
                    continue;
                }
                int dCar = 0, dMoto = 0, dBike = 0;
                double tCar = 0.0, tMoto = 0.0, tBike = 0.0;
                int d; double t;

                if (co1) {
                    if (bai1.co_loai("Car", d, t)) { dCar += d; tCar += t; }
                    if (bai1.co_loai("Motorcycle", d, t)) { dMoto += d; tMoto += t; }
                    if (bai1.co_loai("Bicycle", d, t)) { dBike += d; tBike += t; }
                }
                if (co2) {
                    if (bai2.co_loai("Car", d, t)) { dCar += d; tCar += t; }
                    if (bai2.co_loai("Motorcycle", d, t)) { dMoto += d; tMoto += t; }
                    if (bai2.co_loai("Bicycle", d, t)) { dBike += d; tBike += t; }
                }
                if (co3) {
                    if (bai3.co_loai("Car", d, t)) { dCar += d; tCar += t; }
                    if (bai3.co_loai("Motorcycle", d, t)) { dMoto += d; tMoto += t; }
                    if (bai3.co_loai("Bicycle", d, t)) { dBike += d; tBike += t; }
                }

                cout << "\n=== BAO CAO PHI DO XE TRUNG BINH ===\n";
                cout << "1. Toan he thong:\n" << fixed << setprecision(2);
                cout << "  - Car       : ";
                if (dCar > 0) cout << "$" << (tCar / dCar) << " (" << dCar << " xe)\n";
                else cout << "Chua co xe\n";

                cout << "  - Motorcycle: ";
                if (dMoto > 0) cout << "$" << (tMoto / dMoto) << " (" << dMoto << " xe)\n";
                else cout << "Chua co xe\n";

                cout << "  - Bicycle   : ";
                if (dBike > 0) cout << "$" << (tBike / dBike) << " (" << dBike << " xe)\n";
                else cout << "Chua co xe\n";

                cout << "2. Chi tiet theo tung bai:\n";
                if (co1) in_bao_cao_bai(bai1);
                if (co2) in_bao_cao_bai(bai2);
                if (co3) in_bao_cao_bai(bai3);
            }
            else if (chon == 9) {
                cout << "Da thoat chuong trinh. Tam biet!\n";
                break;
            }
            else {
                cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
            }
        }
    }
};

int main() {
    SystemInterface app;
    app.runMenu();
    return 0;
}
