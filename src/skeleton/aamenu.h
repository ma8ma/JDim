// ライセンス: GPL2

//
// AA 選択ポップアップメニュークラス
//

#ifndef _AAMENU_H
#define _AAMENU_H
#ifndef USE_GTKMM4

#include <gtkmm.h>
#include <map>

#include "popupwinbase.h"

#include "jdlib/sigc_compat.h"

namespace SKELETON
{
    typedef JDLIB::compat::signal< void(const std::string&) > SIG_AAMENU_SELECTED;

    class AAMenu : public Gtk::Menu
    {
        SIG_AAMENU_SELECTED m_sig_selected;

        Gtk::Window& m_parent;
        SKELETON::PopupWinBase m_popup;
        Gtk::TextView m_textview;

        std::map< Gtk::MenuItem*, int > m_map_items;

        Gtk::MenuItem* m_activeitem{};

      public:

        explicit AAMenu( Gtk::Window& parent );
        ~AAMenu() override;

        // 選択されたらemitされる
        SIG_AAMENU_SELECTED sig_selected() { return m_sig_selected; }

      protected:

        void on_map() override;
        void on_hide() override;
#ifndef USE_GTKMM4
        bool on_key_press_event (GdkEventKey* event) override;
#endif

      private:

        int get_size() const;

        void set_text( const std::string& text );
        void create_menuitem( Gtk::Menu* menu, const int id );
        void create_popupmenu();

        bool move_down();
        bool move_up();

        void slot_select_item( Gtk::MenuItem* item );
        void slot_configured_popup( int width, int height );
        void slot_aainput_menu_clicked( Gtk::MenuItem* item );
    };
}

#endif // USE_GTKMM4
#endif
