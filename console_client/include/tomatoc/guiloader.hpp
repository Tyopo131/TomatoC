#include <cmrc/cmrc.hpp>
#include <gtkmm/builder.h>
namespace tomatoc {
    extern Glib::RefPtr<Gtk::Builder> gui;
    namespace gui_loader {
        void init();
    }
}
