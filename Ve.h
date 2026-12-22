#ifndef VE_H
#define VE_H

#include <string>
#include <memory>

#include "PhuongTien.h"
#include "ThoiGian.h"

using namespace std;

class BangGia;

// =====================================================
// TV2 - TRAN BAO CHI
// QUAN LY VE LUOT VA VE THANG
// =====================================================

const long long GIA_THANG = 150000;

class Ve {
protected:
    string ma;
    unique_ptr<PhuongTien> xe;
    ThoiGian vao;
    bool dangTrongBai;

public:
    Ve(const string& ma, unique_ptr<PhuongTien> xe);
    virtual ~Ve();

    string getMa() const;
    const PhuongTien& getXe() const;
    ThoiGian getVao() const;
    bool trongBai() const;

    void vaoBai(const ThoiGian& t);
    void raBai();

    virtual long long tinhPhi(
        const ThoiGian& ra,
        const BangGia& gia
    ) const = 0;

    virtual bool dungMotLan() const = 0;

    virtual bool conHieuLuc(
        const ThoiGian& t
    ) const = 0;
};

class VeLuot : public Ve {
public:
    VeLuot(const string& ma, unique_ptr<PhuongTien> xe);

    long long tinhPhi(
        const ThoiGian& ra,
        const BangGia& gia
    ) const override;

    bool dungMotLan() const override;

    bool conHieuLuc(
        const ThoiGian& t
    ) const override;
};

class VeThang : public VeLuot {
private:
    ThoiGian han;

public:
    VeThang(
        const string& ma,
        unique_ptr<PhuongTien> xe,
        const ThoiGian& dangKy
    );

    ThoiGian getHan() const;

    long long tinhPhi(
        const ThoiGian& ra,
        const BangGia& gia
    ) const override;

    bool dungMotLan() const override;

    bool conHieuLuc(
        const ThoiGian& t
    ) const override;
};

struct DangKy {
    string ma;
    long long phi;
    ThoiGian han;
};

int gio(long long soPhut);

#endif
