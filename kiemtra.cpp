#include <iostream>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class Work {
private:
    static int maTuTang;
    int maCongViec;
    string noiDung;
    int thoiGianCanThucHien; 
    string thoiGianTao; 
    string trangThai;

public:
    
    Work() {
        maTuTang++;
        maCongViec = maTuTang;
        noiDung = "";
        thoiGianCanThucHien = 0;
        thoiGianTao = layNgayHienTai();
        trangThai = "Ðang làm";
    }

    Work(string nd, int tg) {
        maTuTang++;
        maCongViec = maTuTang;
        noiDung = nd;
        thoiGianCanThucHien = tg;
        thoiGianTao = layNgayHienTai();
        trangThai = "Ðang làm";
    }

    int getMaCongViec() const { return maCongViec; }
    string getNoiDung() const { return noiDung; }
    int getThoiGianCanThucHien() const { return thoiGianCanThucHien; }
    string getThoiGianTao() const { return thoiGianTao; }
    string getTrangThai() const { return trangThai; }

    void setNoiDung(string nd) { noiDung = nd; }
    void setThoiGianCanThucHien(int tg) { thoiGianCanThucHien = tg; }
    void setTrangThai(string tt) { trangThai = tt; }

    string layNgayHienTai() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        
        string ngay = "";
        // Them so 0 vao truoc ngay neu nhan hon 10
        if (ltm->tm_mday < 10) ngay += "0";
        ngay += to_string(ltm->tm_mday);
        ngay += "/";
        
        // Them so 0 vao truoc thang neu nhan hon 10
        if ((1 + ltm->tm_mon) < 10) ngay += "0";
        ngay += to_string(1 + ltm->tm_mon);
        ngay += "/";
        
        ngay += to_string(1900 + ltm->tm_year);
        return ngay;
    }

    void nhapThongTin() {
        cout << "Nhap noi dung cong viec: ";
        cin.ignore();
        getline(cin, noiDung);
        
        cout << "Nhap thoi gian can thuc hien (so gio): ";
        cin >> thoiGianCanThucHien;
    }

    void xuatThongTin() const {
        cout << "Ma CV: " << maCongViec 
             << " | Noi dung: " << noiDung
             << " | Thoi gian: " << thoiGianCanThucHien << " gio"
             << " | Ngay tao: " << thoiGianTao
             << " | Trang thai: " << trangThai << endl;
    }
};

int Work::maTuTang = 0;

class WorkManager {
private:
    vector<Work> danhSachCongViec;

public:
    void themCongViec() {
        Work cv;
        cv.nhapThongTin();
        
        if (cv.getThoiGianCanThucHien() <= 0) {
            cout << "Thoi gian phai la so duong!\n" << endl;
            return;
        }
        
        danhSachCongViec.push_back(cv);
        cout << "Da them cong viec thanh cong!\n" << endl;
    }

    void hienThiDanhSach() {
        if (danhSachCongViec.empty()) {
            cout << "Danh sach cong viec trong!\n" << endl;
            return;
        }
        cout << "\n========== DANH SACH CONG VIEC ==========\n";
        for (const auto& cv : danhSachCongViec) {
            cv.xuatThongTin();
        }
        cout << "==========================================\n" << endl;
    }

    void capNhatNoiDung() {
        if (danhSachCongViec.empty()) {
            cout << "Danh sach cong viec trong!\n" << endl;
            return;
        }
        
        int ma;
        cout << "\n=== CAP NHAT NOI DUNG CONG VIEC ===" << endl;
        cout << "Nhap ma cong viec can cap nhat: ";
        cin >> ma;
        cin.ignore();
        
        bool timThay = false;
        for (auto& cv : danhSachCongViec) {
            if (cv.getMaCongViec() == ma) {
                string noiDungMoi;
                cout << "Noi dung hien tai: " << cv.getNoiDung() << endl;
                cout << "Nhap noi dung moi: ";
                getline(cin, noiDungMoi);
                cv.setNoiDung(noiDungMoi);
                cout << "Da cap nhat thanh cong!\n" << endl;
                timThay = true;
                break;
            }
        }
        
        if (!timThay) {
            cout << "Khong tim thay cong viec voi ma " << ma << "!\n" << endl;
        }
    }

    void thayDoiTrangThai() {
        if (danhSachCongViec.empty()) {
            cout << "Danh sach cong viec trong!\n" << endl;
            return;
        }
        
        int ma;
        cout << "\n=== THAY DOI TRANG THAI CONG VIEC ===" << endl;
        cout << "Nhap ma cong viec can thay doi trang thai: ";
        cin >> ma;
        cin.ignore();
        
        bool timThay = false;
        for (auto& cv : danhSachCongViec) {
            if (cv.getMaCongViec() == ma) {
                if (cv.getTrangThai() != "Ðang làm") {
                    cout << "Chi co the thay doi trang thai cho cong viec dang o trang thai 'Dang lam'!\n" << endl;
                    return;
                }
                
                int luaChon;
                cout << "Trang thai hien tai: " << cv.getTrangThai() << endl;
                cout << "Chon trang thai moi:" << endl;
                cout << "1. Hoan thanh" << endl;
                cout << "2. Ko hoan thanh" << endl;
                cout << "Lua chon cua ban: ";
                cin >> luaChon;
                cin.ignore();
                
                if (luaChon == 1) {
                    cv.setTrangThai("Hoàn thành");
                    cout << "Da thay doi trang thai thanh cong!\n" << endl;
                } else if (luaChon == 2) {
                    cv.setTrangThai("Không hoàn thành");
                    cout << "Da thay doi trang thai thanh cong!\n" << endl;
                } else {
                    cout << "Lua chon khong hop le!\n" << endl;
                    return;
                }
                
                timThay = true;
                break;
            }
        }
        
        if (!timThay) {
            cout << "Khong tim thay cong viec voi ma " << ma << "!\n" << endl;
        }
    }

    void locTheoTrangThai() {
        if (danhSachCongViec.empty()) {
            cout << "Danh sach cong viec trong!\n" << endl;
            return;
        }
        
        int luaChon;
        string trangThaiCanLoc;
        
        cout << "\n=== LOC CONG VIEC THEO TRANG THAI ===" << endl;
        cout << "Chon trang thai de loc:" << endl;
        cout << "1. Dang lam" << endl;
        cout << "2. Hoan thanh" << endl;
        cout << "3. Ko hoan thanh" << endl;
        cout << "Lua chon cua ban: ";
        cin >> luaChon;
        cin.ignore();
        
        switch (luaChon) {
            case 1:
                trangThaiCanLoc = "Ðang làm";
                break;
            case 2:
                trangThaiCanLoc = "Hoàn thành";
                break;
            case 3:
                trangThaiCanLoc = "Không hoàn thành";
                break;
            default:
                cout << "Lua chon khong hop le!\n" << endl;
                return;
        }
        
        vector<Work> ketQua;
        for (const auto& cv : danhSachCongViec) {
            if (cv.getTrangThai() == trangThaiCanLoc) {
                ketQua.push_back(cv);
            }
        }
        
        if (ketQua.empty()) {
            cout << "Khong co cong viec nao o trang thai '" << trangThaiCanLoc << "'!\n" << endl;
        } else {
            cout << "\n========== CONG VIEC - " << trangThaiCanLoc << " ==========\n";
            for (const auto& cv : ketQua) {
                cv.xuatThongTin();
            }
            cout << "==========================================\n" << endl;
        }
    }
};

int main() {
    WorkManager manager;
    int luaChon;
    
    do {
        cout << "-------------------MENU----------------------" << endl;
        cout << "1. Hien thi danh sach" << endl;
        cout << "2. Them cong viec" << endl;
        cout << "3. Cap nhat noi dung CV" << endl;
        cout << "4. Chuyen trang thai" << endl;
        cout << "5. Loc cong viec theo trang thai" << endl;
        cout << "6. Thoat" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "Lua chon cua ban: ";
        cin >> luaChon;
        cin.ignore();
        
        switch (luaChon) {
            case 1:
                manager.hienThiDanhSach();
                break;
            case 2:
                manager.themCongViec();
                break;
            case 3:
                manager.capNhatNoiDung();
                break;
            case 4:
                manager.thayDoiTrangThai();
                break;
            case 5:
                manager.locTheoTrangThai();
                break;
            case 6:
                cout << "Cam on ban da su dung chuong trinh!" << endl;
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon lai.\n" << endl;
        }
    } while (luaChon != 6);
    
    return 0;
}


