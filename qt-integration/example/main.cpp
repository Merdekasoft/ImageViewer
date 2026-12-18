// Contoh: jendela tanpa titlebar bawaan dengan tombol BOS di kanan atas.
#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

#include "bos_window_controls.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowFlag(Qt::FramelessWindowHint, true);
    window.setWindowTitle(QStringLiteral("Contoh BOS"));
    window.resize(520, 300);

    auto *root = new QVBoxLayout(&window);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // Titlebar buatan sendiri
    auto *titleBar = new QWidget(&window);
    titleBar->setObjectName(QStringLiteral("titleBar"));
    titleBar->setFixedHeight(46);
    titleBar->setStyleSheet(QStringLiteral("#titleBar { background: #f0f0f0; border-bottom: 1px solid #d6d6d6; }"));
    auto *bar = new QHBoxLayout(titleBar);
    bar->setContentsMargins(14, 0, 14, 0);
    bar->addWidget(new QLabel(QStringLiteral("Contoh BOS"), titleBar));
    bar->addStretch(1);
    bar->addWidget(new bos::WindowControls(titleBar));  // <- satu baris ini yang menyeragamkan tombol
    new bos::TitleBarDragFilter(titleBar);               // seret untuk memindah, klik dua kali untuk maximize

    root->addWidget(titleBar);
    root->addStretch(1);
    window.show();
    return app.exec();
}
