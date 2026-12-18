#pragma once

#include <QColor>
#include <QPalette>
#include <QString>

class QApplication;

// Tema photo viewer: varian Terang (Windows 7 Abu-abu) dan Gelap.
namespace Theme {

enum class Variant { Light, Dark };

void setVariant(Variant v);
Variant variant();
bool isDark();

// Warna aksen (seleksi, tombol aktif).
inline const QColor kAccent(0x3d, 0x8b, 0xfd);

// Terapkan style Fusion, font, palet, dan stylesheet ke aplikasi.
void apply(QApplication& app);

QString styleSheet();
QPalette palette();

// Warna permukaan yang aware terhadap varian tema.
QColor surfaceColor();   // background jendela utama
QColor baseColor();      // area isi
QColor textColor();      // teks utama
QColor mutedColor();     // teks redum
QColor borderColor();    // garis pemisah
QColor hoverColor();     // latar saat hover
QColor disabledColor();  // elemen nonaktif

}  // namespace Theme
