// Photo Viewer — versi Qt6 dari Windows Photo Viewer (gaya Windows 7)
#include <QtWidgets>
#include <QtPrintSupport>
#include <algorithm>
#include <functional>

#include "Theme.h"
#include "bos_window_controls.h"

// ---------------------------------------------------------------- ImageView
class ImageView : public QWidget {
public:
    std::function<void(int)> onNavigate;
    std::function<void()> onClick;

    explicit ImageView(QWidget *p = nullptr) : QWidget(p) { setMinimumSize(240, 160); }

    void setBackground(const QColor &c) { m_bg = c; update(); }
    void setPixmap(const QPixmap &pm) { m_pm = pm; fit(); }
    const QPixmap &pixmap() const { return m_pm; }
    bool hasImage() const { return !m_pm.isNull(); }

    void fit() { m_fit = true; m_off = QPointF(); update(); }
    double scale() const {
        if (m_pm.isNull()) return 1.0;
        if (m_fit) {
            double s = std::min(double(width()) / m_pm.width(), double(height()) / m_pm.height());
            return std::min(1.0, s);
        }
        return m_scale;
    }
    void setScale(double s) {
        m_scale = std::clamp(s, 0.02, 32.0);
        m_fit = false;
        clampOff();
        update();
    }
    void zoomBy(double f) { setScale(scale() * f); }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.fillRect(rect(), m_bg);
        if (m_pm.isNull()) return;
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        double s = scale();
        double w = m_pm.width() * s, h = m_pm.height() * s;
        QRectF r((width() - w) / 2 + m_off.x(), (height() - h) / 2 + m_off.y(), w, h);
        p.drawPixmap(r, m_pm, QRectF(m_pm.rect()));
    }
    void resizeEvent(QResizeEvent *) override { clampOff(); }
    void wheelEvent(QWheelEvent *e) override {
        int dy = e->angleDelta().y();
        if (dy == 0) return;
        if (e->modifiers() & Qt::ControlModifier) zoomBy(dy > 0 ? 1.15 : 1 / 1.15);
        else if (onNavigate) onNavigate(dy > 0 ? -1 : 1);
    }
    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() == Qt::LeftButton) {
            m_drag = true;
            m_last = e->position();
            if (onClick) onClick();
        }
    }
    void mouseMoveEvent(QMouseEvent *e) override {
        if (!m_drag) return;
        m_off += e->position() - m_last;
        m_last = e->position();
        clampOff();
        update();
    }
    void mouseReleaseEvent(QMouseEvent *) override { m_drag = false; }

private:
    void clampOff() {
        if (m_pm.isNull()) return;
        double s = scale();
        double mx = std::max(0.0, (m_pm.width() * s - width()) / 2);
        double my = std::max(0.0, (m_pm.height() * s - height()) / 2);
        m_off.setX(std::clamp(m_off.x(), -mx, mx));
        m_off.setY(std::clamp(m_off.y(), -my, my));
    }
    QPixmap m_pm;
    QColor m_bg = Theme::surfaceColor();
    bool m_fit = true, m_drag = false;
    double m_scale = 1.0;
    QPointF m_off, m_last;
};

// -------------------------------------------------------------- GlassButton
class GlassButton : public QAbstractButton {
public:
    enum Kind { Zoom, Fit, Prev, Next, Slide, RotL, RotR };

    explicit GlassButton(Kind k, QWidget *p = nullptr) : QAbstractButton(p), m_k(k) {
        setCursor(Qt::PointingHandCursor);
        setAttribute(Qt::WA_Hover);
        if (k == Slide) setFixedSize(60, 60);
        else if (k == Prev || k == Next) setFixedSize(46, 32);
        else if (k == Zoom) setFixedSize(46, 32);
        else setFixedSize(38, 32);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QPointF c(width() / 2.0, height() / 2.0);
        const bool hot = underMouse() && isEnabled(), down = isDown();

        if (m_k == Slide) { paintSlide(p, c, hot, down); return; }

        // Hover tidak lagi menggambar kotak (terlihat jelek); hanya umpan balik
        // saat ditekan yang memakai highlight lembut.
        if (down) {
            QRectF r = QRectF(rect()).adjusted(1, 1, -1, -1);
            QLinearGradient g(r.topLeft(), r.bottomLeft());
            g.setColorAt(0, QColor(255, 255, 255, 120));
            g.setColorAt(1, QColor(190, 210, 235, 200));
            p.setPen(QPen(QColor("#7f98ba"), 1));
            p.setBrush(g);
            p.drawRoundedRect(r, 4, 4);
        }

        QColor col = isEnabled() ? (hot ? QColor("#1e3f6b") : QColor("#35567f")) : QColor("#9aa6b5");
        p.setPen(QPen(col, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(col);

        switch (m_k) {
        case Prev: case Next: {
            p.save();
            p.translate(c);
            if (m_k == Next) p.scale(-1, 1);
            p.drawLine(QPointF(-6, -6), QPointF(-6, 6));
            QPolygonF t; t << QPointF(5, -7) << QPointF(5, 7) << QPointF(-3, 0);
            p.setPen(Qt::NoPen);
            p.drawPolygon(t);
            p.restore();
            break; }
        case RotL: case RotR: {
            p.save();
            p.translate(c);
            if (m_k == RotR) p.scale(-1, 1);
            p.setBrush(Qt::NoBrush);
            QRectF r(-7, -7, 14, 14);
            p.drawArc(r, 60 * 16, 250 * 16);
            double a = qDegreesToRadians(310.0);
            QPointF pos(7 * std::cos(a), -7 * std::sin(a));
            QPointF dir(-std::sin(a), -std::cos(a));
            QPointF nrm(-dir.y(), dir.x());
            QPolygonF t;
            t << pos + dir * 4 << pos + nrm * 4 << pos - nrm * 4;
            p.setPen(Qt::NoPen);
            p.setBrush(col);
            p.drawPolygon(t);
            p.restore();
            break; }
        case Zoom: {
            QPointF lc = c + QPointF(-5, -2);
            p.setBrush(QColor(255, 255, 255, 120));
            p.setPen(QPen(col, 2));
            p.drawEllipse(lc, 6.5, 6.5);
            p.setPen(QPen(col, 3.2, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(lc + QPointF(5, 5), lc + QPointF(10, 10));
            p.setPen(QPen(col, 1.8, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(lc + QPointF(-3, 0), lc + QPointF(3, 0));
            p.drawLine(lc + QPointF(0, -3), lc + QPointF(0, 3));
            QPolygonF t; t << c + QPointF(10, 1) << c + QPointF(17, 1) << c + QPointF(13.5, 5);
            p.setPen(Qt::NoPen);
            p.setBrush(col);
            p.drawPolygon(t);
            break; }
        case Fit: {
            p.setPen(Qt::NoPen);
            p.drawRect(QRectF(c.x() - 3, c.y() - 2, 6, 4));
            auto tri = [&](QPointF a, QPointF b, QPointF d) { QPolygonF t; t << a << b << d; p.drawPolygon(t); };
            tri(c + QPointF(0, -9), c + QPointF(-3.5, -5), c + QPointF(3.5, -5));
            tri(c + QPointF(0, 9), c + QPointF(-3.5, 5), c + QPointF(3.5, 5));
            tri(c + QPointF(-10, 0), c + QPointF(-6, -3.5), c + QPointF(-6, 3.5));
            tri(c + QPointF(10, 0), c + QPointF(6, -3.5), c + QPointF(6, 3.5));
            break; }
        default: break;
        }
    }

private:
    void paintSlide(QPainter &p, QPointF c, bool hot, bool down) {
        QRectF outer(c.x() - 29, c.y() - 29, 58, 58);
        QLinearGradient og(outer.topLeft(), outer.bottomLeft());
        og.setColorAt(0, QColor("#ffffff"));
        og.setColorAt(1, QColor("#aab6c6"));
        p.setPen(QPen(QColor("#7f8ea4"), 1.2));
        p.setBrush(og);
        p.drawEllipse(outer);
        QRectF in = outer.adjusted(5, 5, -5, -5);
        QRadialGradient g(c.x(), c.y() - 10, 34);
        g.setColorAt(0, hot ? QColor("#a4dcff") : QColor("#7cc4ff"));
        g.setColorAt(0.45, QColor("#1c74dc"));
        g.setColorAt(1, QColor("#0a2f86"));
        p.setPen(QPen(QColor("#0a2a78"), 1));
        p.setBrush(g);
        p.drawEllipse(in);
        QLinearGradient sh(in.topLeft(), in.center());
        sh.setColorAt(0, QColor(255, 255, 255, 120));
        sh.setColorAt(1, QColor(255, 255, 255, 0));
        p.setPen(Qt::NoPen);
        p.setBrush(sh);
        p.drawEllipse(in.adjusted(4, 2, -4, -in.height() / 2));
        QRectF m(c.x() - 11, c.y() - 8, 22, 15);
        QLinearGradient mg(m.topLeft(), m.bottomLeft());
        mg.setColorAt(0, QColor("#ffffff"));
        mg.setColorAt(1, QColor("#b5d2f5"));
        p.setPen(QPen(QColor(255, 255, 255, 230), 1.2));
        p.setBrush(mg);
        p.drawRoundedRect(m, 2, 2);
        p.setBrush(QColor("#2f6fd0"));
        p.setPen(Qt::NoPen);
        p.drawRect(m.adjusted(3, 3, -3, -3));
        p.setBrush(QColor("#e8f2ff"));
        p.drawRect(QRectF(c.x() - 6, c.y() + 8, 12, 2.5));
        if (down) {
            p.setBrush(QColor(0, 0, 0, 55));
            p.drawEllipse(outer);
        }
    }
    Kind m_k;
};

// --------------------------------------------------------------------- Pill
class Pill : public QWidget {
public:
    explicit Pill(QWidget *p = nullptr) : QWidget(p) {}
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QRectF r(1, height() / 2.0 - 17, width() - 2, 34);
        QLinearGradient g(r.topLeft(), r.bottomLeft());
        g.setColorAt(0, QColor("#fafbfc"));
        g.setColorAt(0.5, QColor("#e7ebf0"));
        g.setColorAt(0.5001, QColor("#d6dce4"));
        g.setColorAt(1, QColor("#eef1f5"));
        p.setPen(QPen(QColor("#8e9aab"), 1.2));
        p.setBrush(g);
        p.drawRoundedRect(r, 17, 17);
    }
};

// --------------------------------------------------------------- TitleBar
class TitleBar : public QWidget {
public:
    explicit TitleBar(QWidget *p = nullptr) : QWidget(p) {
        setFixedHeight(44);
        setAttribute(Qt::WA_StyledBackground, true);
        auto *hl = new QHBoxLayout(this);
        hl->setContentsMargins(12, 0, 8, 0);
        hl->setSpacing(0);

        m_icon = new QLabel(this);
        m_icon->setFixedSize(18, 18);
        m_icon->setScaledContents(true);
        m_icon->setPixmap(windowIcon().pixmap(18, 18));
        hl->addWidget(m_icon);

        m_title = new QLabel("Photo Viewer", this);
        QFont f = font(); f.setPixelSize(12); f.setBold(true);
        m_title->setFont(f);
        m_title->setAlignment(Qt::AlignCenter);
        m_title->setStyleSheet(QString("color:%1; background: transparent;").arg(Theme::textColor().name()));

        hl->addStretch(1);
        hl->addWidget(m_title);
        hl->addStretch(1);

        hl->addSpacing(8);
        // Tombol BOS: digambar dari SVG dekorasi KWin yang sama, ikut berubah saat tema diganti.
        m_controls = new bos::WindowControls(this);
        hl->addWidget(m_controls);

        // Pasang filter seret titlebar yang kompatibel Wayland (startSystemMove).
        new bos::TitleBarDragFilter(this);
    }
    void setTitle(const QString &t) { m_title->setText(t); }
    void setControlsVisible(bool v) { if (m_controls) m_controls->setVisible(v); }
    void setIcon(const QPixmap &pix) { m_icon->setPixmap(pix); }

protected:
    bool eventFilter(QObject *obj, QEvent *e) override {
        if (e->type() == QEvent::ThemeChange) {
            m_title->setStyleSheet(QString("color:%1; background: transparent;").arg(Theme::textColor().name()));
            update();
        }
        return QWidget::eventFilter(obj, e);
    }

private:
    QLabel *m_icon = nullptr;
    QLabel *m_title = nullptr;
    bos::WindowControls *m_controls = nullptr;
};

// --------------------------------------------------------------- MainWindow
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(const QString &path) {
        setWindowTitle("Photo Viewer");
        // Ikon aplikasi untuk titlebar borderless dan panel global menu.
        QIcon appIcon = QIcon::fromTheme(QStringLiteral("photoviewer"));
        if (appIcon.isNull()) {
            for (const QString &p : {QStringLiteral("/usr/share/icons/hicolor/scalable/apps/photoviewer.svg"),
                                     QCoreApplication::applicationDirPath() + QStringLiteral("/../share/icons/hicolor/scalable/apps/photoviewer.svg"),
                                     QStringLiteral("photoviewer.svg")})
                if (QFile::exists(p)) { appIcon = QIcon(p); break; }
        }
        setWindowIcon(appIcon);
        // FramelessWindowHint + WA_TranslucentBackground: titlebar sendiri, transparan,
        // kompatibel Wayland (startSystemMove di bos::TitleBarDragFilter).
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground, true);
        buildUi();
        updateMaximizedState();
        if (!path.isEmpty()) load(path);
    }

    void openDialog() {
        QStringList f;
        for (auto &x : QImageReader::supportedImageFormats()) f << "*." + QString::fromLatin1(x);
        QString p = QFileDialog::getOpenFileName(this, "Open", QString(),
                        "Pictures (" + f.join(' ') + ");;All files (*)");
        if (!p.isEmpty()) load(p);
    }

private:
    // ---------- UI
    void buildUi() {
        constexpr int kShadowMargin = 12;

        // Shadow host: transparan, memberi ruang untuk bayangan di sekitar frame.
        m_shadowHost = new QWidget;
        m_shadowHost->setAttribute(Qt::WA_TranslucentBackground, true);

        // Frame isi: latar sesuai tema, sudut membulat.
        m_frame = new QFrame(m_shadowHost);
        m_frame->setObjectName("appFrame");
        m_frame->setStyleSheet(QString("QFrame#appFrame { background: %1; border-radius: 10px; }")
                               .arg(Theme::surfaceColor().name()));

        auto *shadow = new QGraphicsDropShadowEffect(m_shadowHost);
        shadow->setBlurRadius(16);
        shadow->setColor(QColor(0, 0, 0, 100));
        shadow->setOffset(0, 4);
        m_shadowHost->setGraphicsEffect(shadow);

        auto *hostLayout = new QVBoxLayout(m_shadowHost);
        hostLayout->setContentsMargins(kShadowMargin, kShadowMargin, kShadowMargin, kShadowMargin);
        hostLayout->setSpacing(0);
        hostLayout->addWidget(m_frame);

        auto *v = new QVBoxLayout(m_frame);
        v->setContentsMargins(0, 0, 0, 0);
        v->setSpacing(0);

        // --- titlebar custom (mengganti titlebar bawaan sistem)
        m_titleBar = new TitleBar(m_frame);
        m_titleBar->setTitle(windowTitle());
        m_titleBar->setIcon(windowIcon().pixmap(18, 18));
        v->addWidget(m_titleBar);

        // --- menu bar (terdaftar ke global menu seperti bMusic; disembunyikan visual)
        m_menuBar = new QMenuBar(this);
        setMenuBar(m_menuBar);
        m_menuBar->setObjectName(QStringLiteral("globalMenu"));
        m_menuBar->setFixedHeight(1);
        m_menuBar->setStyleSheet(QString(
            "QMenuBar { background: %1; border-bottom: 1px solid %2; padding: 1px 4px; }"
            "QMenuBar::item { background: transparent; padding: 4px 10px; border-radius: 3px; color: %3; }"
            "QMenuBar::item:selected { background: #3d8bfd; color: #ffffff; }")
            .arg(Theme::surfaceColor().name(), Theme::borderColor().name(), Theme::textColor().name()));

        auto *fileMenu = m_menuBar->addMenu("&File");
        fileMenu->addAction("Open…", QKeySequence::Open, this, [this] { openDialog(); });
        fileMenu->addAction("Copy", QKeySequence::Copy, this, [this] {
            if (m_view->hasImage()) QGuiApplication::clipboard()->setPixmap(m_view->pixmap());
        });
        fileMenu->addSeparator();
        fileMenu->addAction("Exit", this, [this] { close(); });

        auto *editMenu = m_menuBar->addMenu("&Edit");
        editMenu->addAction("Rotate Left", QKeySequence("Ctrl+,"), this, [this] { rotate(-90); });
        editMenu->addAction("Rotate Right", QKeySequence("Ctrl+."), this, [this] { rotate(90); });

        auto *viewMenu = m_menuBar->addMenu("&View");
        viewMenu->addAction("Zoom In", QKeySequence::ZoomIn, this, [this] { m_view->zoomBy(1.25); });
        viewMenu->addAction("Zoom Out", QKeySequence::ZoomOut, this, [this] { m_view->zoomBy(0.8); });
        viewMenu->addSeparator();
        for (int pct : {25, 50, 100, 200, 400})
            viewMenu->addAction(QString("%1%").arg(pct), this, [this, pct] { m_view->setScale(pct / 100.0); });
        viewMenu->addSeparator();
        viewMenu->addAction("Best Fit", QKeySequence("Ctrl+0"), this, [this] { m_view->fit(); });
        viewMenu->addSeparator();
        viewMenu->addAction("Slideshow", Qt::Key_F11, this, [this] { toggleSlideshow(); });

        m_actDarkTheme = viewMenu->addAction("Dark Theme");
        m_actDarkTheme->setCheckable(true);
        m_actDarkTheme->setChecked(Theme::isDark());
        connect(m_actDarkTheme, &QAction::triggered, this, [this](bool checked) {
            Theme::setVariant(checked ? Theme::Variant::Dark : Theme::Variant::Light);
            Theme::apply(*qApp);
            m_view->setBackground(Theme::surfaceColor());
            m_titleBar->update();
            m_frame->setStyleSheet(QString("QFrame#appFrame { background: %1; border-radius: 10px; }")
                                   .arg(Theme::surfaceColor().name()));
            m_menuBar->setStyleSheet(QString(
                "QMenuBar { background: %1; border-bottom: 1px solid %2; padding: 1px 4px; }"
                "QMenuBar::item { background: transparent; padding: 4px 10px; border-radius: 3px; color: %3; }"
                "QMenuBar::item:selected { background: #3d8bfd; color: #ffffff; }")
                .arg(Theme::surfaceColor().name(), Theme::borderColor().name(), Theme::textColor().name()));
            m_actDarkTheme->setChecked(Theme::isDark());
            QSettings().setValue(QStringLiteral("theme/dark"), Theme::isDark());
            setStyleSheet(QString(R"(
                #bottomBar { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                             stop:0 %1, stop:0.5 %2, stop:1 %3);
                             border-top: 1px solid %4; }
            )").arg(Theme::surfaceColor().name(),
                    Theme::isDark() ? QColor(0x33,0x33,0x33).name() : QColor(0xd3,0xd9,0xe0).name(),
                    Theme::isDark() ? QColor(0x2a,0x2a,0x2a).name() : QColor(0xbc,0xc4,0xcd).name(),
                    Theme::borderColor().name()));
        });

        auto *printMenu = m_menuBar->addMenu("&Print");
        printMenu->addAction("Print…", QKeySequence::Print, this, [this] { printCurrent(); });

        m_menuBar->addAction("E-&mail", this, [this] {
            QDesktopServices::openUrl(QUrl("mailto:?subject=" + QUrl::toPercentEncoding(QFileInfo(m_path).fileName())));
        });

        auto *helpMenu = m_menuBar->addMenu("&Help");
        helpMenu->addAction("About", this, [this] {
            QMessageBox box(this);
            box.setWindowTitle(tr("About Photo Viewer"));
            box.setIconPixmap(windowIcon().pixmap(64, 64));
            box.setTextFormat(Qt::RichText);
            box.setText(
                "<div style='min-width:380px; font-family:Segoe UI, Helvetica Neue, Noto Sans, sans-serif;'>"
                "<h2 style='margin:0 0 4px 0; font-size:20px; color:#1e3f6b;'>Photo Viewer</h2>"
                "<p style='margin:0 0 6px 0; color:#35567f; font-weight:bold;'>Version 1.0.0</p>"
                "<p style='margin:0 0 12px 0; color:#4a4a4a;'>A Windows 7 style image viewer built with Qt6.</p>"
                "<hr style='border:none; border-top:1px solid #d0d0d0; margin:8px 0;'>"
                "<p style='margin:0 0 6px 0; color:#262626;'><b>Keyboard shortcuts</b></p>"
                "<table style='margin-left:6px; border-collapse:collapse;'>"
                "<tr><td style='padding:2px 12px 2px 0;'>← / → / PgUp / PgDn</td><td style='padding:2px 0;'>Previous / next image</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>Ctrl + scroll / +/-</td><td style='padding:2px 0;'>Zoom in / out</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>Ctrl + 0</td><td style='padding:2px 0;'>Fit to window</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>Ctrl + , / Ctrl + .</td><td style='padding:2px 0;'>Rotate left / right</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>F11</td><td style='padding:2px 0;'>Slideshow</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>Del</td><td style='padding:2px 0;'>Delete to trash</td></tr>"
                "<tr><td style='padding:2px 12px 2px 0;'>Ctrl + C</td><td style='padding:2px 0;'>Copy to clipboard</td></tr>"
                "</table>"
                "<p style='margin:12px 0 0 0; color:#8a8a8a; font-size:11px;'>&copy; 2026 lia &mdash; All rights reserved.</p>"
                "</div>");
            box.setStandardButtons(QMessageBox::Ok);
            box.setMinimumWidth(420);
            box.exec();
        });

        // --- image area
        m_view = new ImageView(m_frame);
        m_view->onNavigate = [this](int d) { go(d); };
        m_view->onClick = [this] { if (m_slideTimer.isActive()) stopSlideshow(); };
        v->addWidget(m_view, 1);

        // --- bottom bar
        m_bottom = new QWidget(m_frame);
        m_bottom->setObjectName("bottomBar");
        m_bottom->setAttribute(Qt::WA_StyledBackground);
        m_bottom->setFixedHeight(72);
        auto *bl = new QHBoxLayout(m_bottom);
        bl->setContentsMargins(0, 0, 0, 0);
        bl->addStretch();

        auto *pill = new Pill;
        pill->setFixedHeight(64);
        auto *pl = new QHBoxLayout(pill);
        pl->setContentsMargins(10, 0, 10, 0);
        pl->setSpacing(0);

        auto *zoom = new GlassButton(GlassButton::Zoom);
        auto *fitB = new GlassButton(GlassButton::Fit);
        auto *prev = new GlassButton(GlassButton::Prev);
        auto *slide = new GlassButton(GlassButton::Slide);
        auto *next = new GlassButton(GlassButton::Next);
        auto *rl = new GlassButton(GlassButton::RotL);
        auto *rr = new GlassButton(GlassButton::RotR);

        for (QWidget *w : {(QWidget *)zoom, (QWidget *)fitB}) pl->addWidget(w);
        pl->addSpacing(10);
        for (QWidget *w : {(QWidget *)prev, (QWidget *)slide, (QWidget *)next}) pl->addWidget(w);
        pl->addSpacing(10);
        pl->addWidget(rl);
        pl->addWidget(rr);
        bl->addWidget(pill);
        bl->addStretch();
        v->addWidget(m_bottom);

        auto *zoomMenu = new QMenu(this);
        zoomMenu->addAction("Zoom in", QKeySequence::ZoomIn, this, [this] { m_view->zoomBy(1.25); });
        zoomMenu->addAction("Zoom out", QKeySequence::ZoomOut, this, [this] { m_view->zoomBy(0.8); });
        zoomMenu->addSeparator();
        for (int pct : {25, 50, 100, 200, 400})
            zoomMenu->addAction(QString("%1%").arg(pct), this, [this, pct] { m_view->setScale(pct / 100.0); });
        zoomMenu->addSeparator();
        zoomMenu->addAction("Best fit", QKeySequence("Ctrl+0"), this, [this] { m_view->fit(); });

        QObject::connect(zoom, &QAbstractButton::clicked, this, [this, zoom, zoomMenu] {
            zoomMenu->popup(zoom->mapToGlobal(QPoint(0, -zoomMenu->sizeHint().height())));
        });
        QObject::connect(fitB, &QAbstractButton::clicked, this, [this] { m_view->fit(); });
        QObject::connect(rl, &QAbstractButton::clicked, this, [this] { rotate(-90); });
        QObject::connect(rr, &QAbstractButton::clicked, this, [this] { rotate(90); });
        QObject::connect(prev, &QAbstractButton::clicked, this, [this] { go(-1); });
        QObject::connect(next, &QAbstractButton::clicked, this, [this] { go(1); });
        QObject::connect(slide, &QAbstractButton::clicked, this, [this] { toggleSlideshow(); });

        // --- shortcut tambahan
        auto sc = [this](const QKeySequence &k, std::function<void()> f) {
            auto *s = new QShortcut(k, this);
            QObject::connect(s, &QShortcut::activated, this, std::move(f));
        };
        sc(Qt::Key_Left, [this] { go(-1); });
        sc(Qt::Key_Right, [this] { go(1); });
        sc(Qt::Key_PageUp, [this] { go(-1); });
        sc(Qt::Key_PageDown, [this] { go(1); });
        sc(QKeySequence("Ctrl+,"), [this] { rotate(-90); });
        sc(QKeySequence("Ctrl+."), [this] { rotate(90); });
        sc(Qt::Key_Escape, [this] { stopSlideshow(); });

        QObject::connect(&m_slideTimer, &QTimer::timeout, this, [this] { go(1); });
        m_slideTimer.setInterval(3000);

        // --- central widget: shadow host di tengah
        auto *central = new QWidget;
        auto *cl = new QVBoxLayout(central);
        cl->setContentsMargins(0, 0, 0, 0);
        cl->addWidget(m_shadowHost);
        setCentralWidget(central);

        // Inisialisasi status maksimasi (bayangan & sudut)
        updateMaximizedState();

        setStyleSheet(QString(R"(
            #bottomBar { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                         stop:0 %1, stop:0.5 %2, stop:1 %3);
                         border-top: 1px solid %4; }
        )").arg(Theme::surfaceColor().name(),
                Theme::isDark() ? QColor(0x33,0x33,0x33).name() : QColor(0xd3,0xd9,0xe0).name(),
                Theme::isDark() ? QColor(0x2a,0x2a,0x2a).name() : QColor(0xbc,0xc4,0xcd).name(),
                Theme::borderColor().name()));
    }

    void toggleMaximized() {
        if (isMaximized()) showNormal();
        else showMaximized();
    }

    bool eventFilter(QObject *obj, QEvent *e) override {
        return QMainWindow::eventFilter(obj, e);
    }

    void changeEvent(QEvent *e) override {
        QMainWindow::changeEvent(e);
        if (e->type() == QEvent::WindowTitleChange && m_titleBar) {
            m_titleBar->setTitle(windowTitle());
        }
        if (e->type() == QEvent::WindowStateChange) {
            updateMaximizedState();
        }
    }

    void updateMaximizedState() {
        const bool maximized = isMaximized();
        if (m_shadowHost) {
            int margins = maximized ? 0 : 12;
            auto *layout = m_shadowHost->layout();
            if (layout) layout->setContentsMargins(margins, margins, margins, margins);
            auto *eff = m_shadowHost->graphicsEffect();
            if (eff) eff->setEnabled(!maximized);
        }
        if (m_frame) {
            m_frame->setStyleSheet(QString("QFrame#appFrame { background: %1; border-radius: %2px; }")
                                   .arg(Theme::surfaceColor().name())
                                   .arg(maximized ? 0 : 10));
        }
        if (m_titleBar)
            m_titleBar->setControlsVisible(!maximized);
    }

    // ---------- loading
    void load(const QString &path) {
        if (!showImage(path)) return;
        QFileInfo fi(path);
        QStringList filters;
        for (auto &f : QImageReader::supportedImageFormats()) filters << "*." + QString::fromLatin1(f);
        QStringList l = QDir(fi.absolutePath()).entryList(filters, QDir::Files, QDir::Name);
        QCollator col;
        col.setNumericMode(true);
        col.setCaseSensitivity(Qt::CaseInsensitive);
        std::sort(l.begin(), l.end(), col);
        m_files = l;
        m_dir = fi.absolutePath();
        m_idx = l.indexOf(fi.fileName());
    }

    bool showImage(const QString &path) {
        QImageReader r(path);
        r.setAutoTransform(true);
        QImage img = r.read();
        if (img.isNull()) {
            QMessageBox::warning(this, "Photo Viewer", "Tidak bisa membuka file:\n" + r.errorString());
            return false;
        }
        m_view->setPixmap(QPixmap::fromImage(img));
        m_path = path;
        setWindowTitle(QFileInfo(path).fileName() + " - Photo Viewer");
        return true;
    }

    void go(int d) {
        if (m_files.size() < 2 || m_idx < 0) return;
        int n = m_files.size();
        m_idx = (m_idx + d + n) % n;
        showImage(m_dir + "/" + m_files[m_idx]);
    }

    void rotate(int deg) {
        if (!m_view->hasImage()) return;
        QTransform t;
        t.rotate(deg);
        m_view->setPixmap(m_view->pixmap().transformed(t, Qt::SmoothTransformation));
    }

    void printCurrent() {
        if (!m_view->hasImage()) return;
        QPrinter pr;
        QPrintDialog dlg(&pr, this);
        if (dlg.exec() != QDialog::Accepted) return;
        QPainter p(&pr);
        const QPixmap &pm = m_view->pixmap();
        QRect r = p.viewport();
        QSize sz = pm.size().scaled(r.size(), Qt::KeepAspectRatio);
        p.setViewport(r.x(), r.y(), sz.width(), sz.height());
        p.setWindow(pm.rect());
        p.drawPixmap(0, 0, pm);
    }

    // ---------- slideshow
    void toggleSlideshow() {
        if (m_slideTimer.isActive()) { stopSlideshow(); return; }
        if (!m_view->hasImage()) return;
        m_wasMax = isMaximized();
        m_menuBar->hide();
        m_titleBar->hide();
        m_bottom->hide();
        m_view->setBackground(Qt::black);
        // Hilangkan gap di pinggir: buang margin bayangan, sudut membulat,
        // dan efek bayangan agar gambar menyentuh tepi layar.
        if (auto *hl = qobject_cast<QVBoxLayout *>(m_shadowHost->layout()))
            hl->setContentsMargins(0, 0, 0, 0);
        m_frame->setStyleSheet(QStringLiteral("QFrame#appFrame { background: #000000; border-radius: 0px; }"));
        if (auto *sh = qobject_cast<QGraphicsDropShadowEffect *>(m_shadowHost->graphicsEffect()))
            sh->setEnabled(false);
        m_shadowHost->setStyleSheet(QStringLiteral("background: #000000;"));
        showFullScreen();
        m_slideTimer.start();
    }
    void stopSlideshow() {
        if (!m_slideTimer.isActive()) return;
        m_slideTimer.stop();
        m_menuBar->show();
        m_titleBar->show();
        m_bottom->show();
        m_view->setBackground(Theme::surfaceColor());
        // Kembalikan tampilan normal dengan bayangan dan sudut membulat.
        updateMaximizedState();
        m_shadowHost->setStyleSheet(QString());
        if (m_wasMax) showMaximized(); else showNormal();
    }

    QWidget *m_bottom = nullptr;
    ImageView *m_view = nullptr;
    QAction *m_actDarkTheme = nullptr;
    QWidget *m_shadowHost = nullptr;
    QFrame *m_frame = nullptr;
    TitleBar *m_titleBar = nullptr;
    QMenuBar *m_menuBar = nullptr;
    QTimer m_slideTimer;
    QStringList m_files;
    QString m_dir, m_path;
    int m_idx = -1;
    bool m_wasMax = false;
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);

    // Nama file desktop untuk global menu (KDE/bos-menubar cocokkan dengan photoviewer.desktop).
    QGuiApplication::setDesktopFileName(QStringLiteral("photoviewer"));

    // Ikon jendela dari tema ikon Breeze (seperti bMusic).
    QIcon::setThemeName(QStringLiteral("breeze"));

    // Muat preferensi tema (Light/Dark) sebelum palet/stylesheet dipasang.
    QSettings themeSettings;
    Theme::setVariant(themeSettings.value(QStringLiteral("theme/dark"), false).toBool()
                          ? Theme::Variant::Dark
                          : Theme::Variant::Light);
    Theme::apply(app);

    QString path = app.arguments().value(1);
    MainWindow w(path);
    w.resize(900, 650);
    w.show();
    if (path.isEmpty()) QTimer::singleShot(0, &w, [&w] { w.openDialog(); });
    return app.exec();
}