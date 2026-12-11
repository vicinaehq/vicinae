#pragma once
#include "theme/colors.hpp"
#include <qobject.h>
#include <qtimer.h>

class ThemeFile;
class ThemeDatabase;

namespace config {
class Manager;
}

enum TextSize { TextRegular, TextTitle, TextSmaller };

class ThemeService : public QObject {
  Q_OBJECT

signals:
  bool themeChanged(const ThemeFile &info) const;

public:
  static ThemeService &instance();

  ThemeService();

  double pointSize(TextSize size) const;

  /**
   * Returns the theme that is currently in use
   */
  const ThemeFile &theme() const;
  ThemeDatabase &db();

  bool setTheme(const QString &name);
  void setTheme(const ThemeFile &info);

  const ThemeFile *findTheme(const QString &id);

  ColorLike getTintColor(SemanticColor tint) const;

  void setFontBasePointSize(double pointSize);

  void reloadCurrentTheme();

  /**
   * Rescan theme files and use the theme with this id for the current system color scheme.
   */
  bool selectTheme(const QString &id, config::Manager &config);
  std::vector<std::shared_ptr<ThemeFile>> themes() const;

protected:
  bool eventFilter(QObject *watched, QEvent *event) override;

private:
  std::shared_ptr<ThemeDatabase> m_themeDb;
  std::unique_ptr<ThemeFile> m_theme;
  QTimer m_paletteDebounce;

  double m_baseFontPointSize = 10;

  ThemeService(const ThemeService &rhs) = delete;
  ThemeService &operator=(const ThemeService &rhs) = delete;
};
