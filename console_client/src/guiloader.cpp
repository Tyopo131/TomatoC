#include <cmrc/cmrc.hpp>
#include <filesystem>
#include <gtkmm/builder.h>
#include <tomatoc/guiloader.hpp>
CMRC_DECLARE(TomatoC_GUI);
namespace tomatoc {
    Glib::RefPtr<Gtk::Builder> gui;
    namespace gui_loader {

        using cmrc::TomatoC_GUI::get_filesystem;
        Glib::RefPtr<Gtk::Builder> load_uifile(std::filesystem::path resource_path) {
            auto file = get_filesystem().open(resource_path);
            return Gtk::Builder::create_from_string(std::string(file.begin(), file.end()));
        }
        bool initialized = false;
        void init() {
            if (initialized)
                return;
            gui = load_uifile("gui/TomatoC.ui");
        }
    }
}
