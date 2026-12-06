#include "capture/screenshot_image.h"
#include "test_check.h"

#include <utility>

namespace {

  void checkCursorExportSelection() {
    using capture::CursorToggleStatus;
    using capture::ScreenshotImage;
    const ScreencopyImage clean{.width = 1, .height = 1, .rgba = {10, 10, 10, 255}};
    const ScreencopyImage withCursor{.width = 1, .height = 1, .rgba = {250, 250, 250, 255}};

    ScreenshotImage visible{
        .image = withCursor,
        .alternative = clean,
        .cursorVisible = true,
        .cursorStatus = CursorToggleStatus::Available,
    };
    TEST_CHECK(visible.imageForCursor(false).rgba == clean.rgba);
    TEST_CHECK(std::move(visible).imageForCursor(false).rgba == clean.rgba);

    ScreenshotImage hidden{
        .image = clean,
        .alternative = withCursor,
        .cursorStatus = CursorToggleStatus::Available,
    };
    TEST_CHECK(std::move(hidden).imageForCursor(true).rgba == withCursor.rgba);

    ScreenshotImage onlyFrame{.image = clean, .cursorStatus = CursorToggleStatus::CaptureFailed};
    TEST_CHECK(std::move(onlyFrame).imageForCursor(false).rgba == clean.rgba);
  }

} // namespace

int main() { return nythera::test::runTest(checkCursorExportSelection); }
