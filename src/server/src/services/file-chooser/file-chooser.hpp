#pragma once
#include "abstract-file-chooser.hpp"

AbstractFileChooser *createPlatformFileChooser(QObject *parent, const FileChooserOptions &options = {});
