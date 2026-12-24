// Rasterises an SVG the way Vicinae does (QSvgRenderer + QPainter, see
// src/server/src/ui/image/image-renderer.cpp), so a sheet can prove an icon
// survives QtSvg and not just a browser.
// Usage: qtsvg-render <in.svg> <out.png> <px> [<in.svg> <out.png> <px> ...]
#include <QGuiApplication>
#include <QImage>
#include <QPainter>
#include <QSvgRenderer>
#include <cstdio>

int main(int argc, char **argv) {
  qputenv("QT_QPA_PLATFORM", "offscreen");
  QGuiApplication app(argc, argv);
  int failed = 0;
  for (int i = 1; i + 2 < argc; i += 3) {
    QSvgRenderer renderer(QString::fromLocal8Bit(argv[i]));
    int const px = atoi(argv[i + 2]);
    if (!renderer.isValid() || px <= 0) {
      fprintf(stderr, "invalid: %s\n", argv[i]);
      ++failed;
      continue;
    }
    QSize const size = renderer.defaultSize().scaled(px, px, Qt::KeepAspectRatio);
    QImage img(size, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    QPainter painter(&img);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    renderer.setAspectRatioMode(Qt::KeepAspectRatio);
    renderer.render(&painter, img.rect());
    painter.end();
    if (!img.save(QString::fromLocal8Bit(argv[i + 1]))) ++failed;
  }
  return failed ? 1 : 0;
}
