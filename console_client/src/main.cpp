#include <argparse/argparse.hpp>
#include <gtkmm-4.0/gtkmm.h>
#include <tomatoc/guiloader.hpp>
using tomatoc::gui;
int main(int argc, char *argv[]) {
    argparse::ArgumentParser parser(argv[0], "");
    parser.add_description("TomatoC can start and stop programs in a nice control panel.");
    parser.parse_args(argc, argv);
    auto app = Gtk::Application::create("me.tyopo.tomatoc");
    tomatoc::gui_loader::init();
    auto main_window = gui->get_widget<Gtk::ApplicationWindow>("main_window");
    app->signal_startup().connect([app, main_window] {
        main_window->set_application(app);
        main_window->present();
    });
    app->run(argc, argv);
    return 0;
}
