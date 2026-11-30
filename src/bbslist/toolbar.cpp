// ライセンス: GPL2

//#define _DEBUG
#include "jddebug.h"
#include "gtkmmversion.h"

#include "toolbar.h"
#include "bbslistadmin.h"

#include "skeleton/view.h"
#include "skeleton/menubutton.h"
#include "skeleton/imgtoolbutton.h"

#include "control/controlutil.h"
#include "control/controlid.h"

#include "icons/iconmanager.h"

#include "config/globalconf.h"

#include "jdlib/gtk_compat.h"

#include "command.h"
#include "session.h"
#include "compmanager.h"
#include "global.h"

using namespace BBSLIST;


BBSListToolBar::BBSListToolBar()
    : SKELETON::ToolBar( BBSLIST::get_admin() )
    , m_tool_label{ JDLIB::compat::Orientation::HORIZONTAL, 0 }
    , m_button_toggle( true, m_label )
{
    m_button_toggle.set_tooltip_arrow( "ページ切り替え\n\nマウスホイール回転でも切り替え可能" );

    m_label.set_xalign( 0 );
    m_label.set_ellipsize( JDLIB::compat::EllipsizeMode::END );
    std::vector< std::string > menu;
    menu.push_back( ITEM_NAME_BBSLISTVIEW );
    menu.push_back( ITEM_NAME_FAVORITEVIEW );
    menu.push_back( ITEM_NAME_HISTVIEW );
    menu.push_back( ITEM_NAME_HIST_BOARDVIEW );
    menu.push_back( ITEM_NAME_HIST_CLOSEVIEW );
    menu.push_back( ITEM_NAME_HIST_CLOSEBOARDVIEW );
    menu.push_back( ITEM_NAME_HIST_CLOSEIMGVIEW );
    m_button_toggle.append_menu( menu );
    m_button_toggle.signal_selected().connect( sigc::mem_fun(*this, &BBSListToolBar::slot_toggle ) );
#ifndef USE_GTKMM4
    // TODO: GTK4 [Scroll] Gtk::EventControllerScroll を追加して signal_scroll に接続し、dx・dy から従来のスクロール方向を判定する。
    m_button_toggle.signal_scroll_event().connect(  sigc::mem_fun( *this, &BBSListToolBar::slot_scroll_event ));
#endif
    m_button_toggle.set_enable_sig_clicked( false );

    JDLIB::compat::box_append_expand( m_tool_label, m_button_toggle );
    JDLIB::compat::box_append_shrink( m_tool_label, *get_button_close() );
    JDLIB::compat::box_append_shrink( *this, m_tool_label );

    BBSListToolBar::pack_buttons();
    add_search_control_mode( CONTROL::MODE_BBSLIST );
}


BBSListToolBar::~BBSListToolBar() noexcept = default;


//
// ボタンのパッキング
//
// virtual
void BBSListToolBar::pack_buttons()
{
    int num = 0;
    for(;;){
        int item = SESSION::get_item_sidebar_toolbar( num );
        if( item == ITEM_END ) break;
        switch( item ){

            case ITEM_SEARCHBOX:
                JDLIB::compat::box_append_expand( get_buttonbar(), *get_tool_search( CORE::COMP_SEARCH_BBSLIST ) );
                break;

            case ITEM_CHECK_UPDATE_ROOT:
                if( ! m_button_check_update_root ){
                    m_button_check_update_root = Gtk::manage( new SKELETON::ImgToolButton( ICON::CHECK_UPDATE_ROOT ) );
                    m_button_check_update_root->signal_clicked().connect( sigc::mem_fun(*this, &BBSListToolBar::slot_check_update_root ) );
                    set_tooltip( *m_button_check_update_root, CONTROL::get_label_motions( CONTROL::CheckUpdateRoot ) );
                }
                JDLIB::compat::box_append_shrink( get_buttonbar(), *m_button_check_update_root );
                break;

            case ITEM_CHECK_UPDATE_OPEN_ROOT:
                if( ! m_button_check_update_open_root ){
                    m_button_check_update_open_root = Gtk::manage( new SKELETON::ImgToolButton( ICON::CHECK_UPDATE_OPEN_ROOT ) );
                    m_button_check_update_open_root->signal_clicked().connect( sigc::mem_fun(*this, &BBSListToolBar::slot_check_update_open_root ) );
                    set_tooltip( *m_button_check_update_open_root, CONTROL::get_label_motions( CONTROL::CheckUpdateOpenRoot ) );
                }
                JDLIB::compat::box_append_shrink( get_buttonbar(), *m_button_check_update_open_root );
                break;

            case ITEM_STOPLOADING:
                if( ! m_button_stop_check_update ) m_button_stop_check_update = get_button_stop();
                JDLIB::compat::box_append_shrink( get_buttonbar(), *m_button_stop_check_update );
                break;

            case ITEM_SEARCH_NEXT:
                JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_down_search() );
                break;

            case ITEM_SEARCH_PREV:
                JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_up_search() );
                break;

            case ITEM_SEPARATOR:
                pack_separator();
                break;
        }
        ++num;
    }

    set_relief();
#ifndef USE_GTKMM4
    show_all_children();
#endif
}



// タブが切り替わった時にDragableNoteBook::set_current_toolbar()から呼び出される( Viewの情報を取得する )
// virtual
void BBSListToolBar::set_view( SKELETON::View* view )
{
    ToolBar::set_view( view );

    if( view ){
        m_label.set_text( view->get_label() );

        if( view->get_url() == URL_BBSLISTVIEW
            || ( ! CONFIG::get_check_update_board() && view->get_url() == URL_HISTBOARDVIEW ) )
        {
            if( m_button_check_update_root ) m_button_check_update_root->set_sensitive( false );
            if( m_button_check_update_open_root ) m_button_check_update_open_root->set_sensitive( false );
            if( m_button_stop_check_update ) m_button_stop_check_update->set_sensitive( false );
        }
        else{
            if( m_button_check_update_root ) m_button_check_update_root->set_sensitive( true );
            if( m_button_check_update_open_root ) m_button_check_update_open_root->set_sensitive( true );
            if( m_button_stop_check_update ) m_button_stop_check_update->set_sensitive( true );
        }
    }
}


/**
 * @brief ボタンのアイコンを再読み込み
 */
void BBSListToolBar::reload_ui_icon()
{
    SKELETON::ToolBar::reload_ui_icon();

    set_button_icon( m_button_check_update_root, ICON::CHECK_UPDATE_ROOT );
    set_button_icon( m_button_check_update_open_root, ICON::CHECK_UPDATE_OPEN_ROOT );
}


void BBSListToolBar::slot_toggle( const int i )
{
#ifdef _DEBUG
     std::cout << "BBSListToolBar::slot_toggle = " << get_url() << " i = " << i << std::endl;
#endif

     switch( i ){

         case 0:
             if( get_url() != URL_BBSLISTVIEW ) CORE::core_set_command( "switch_sidebar", URL_BBSLISTVIEW );
             break;

         case 1:
             if( get_url() != URL_FAVORITEVIEW ) CORE::core_set_command( "switch_sidebar", URL_FAVORITEVIEW );
             break;

         case 2:
             if( get_url() != URL_HISTTHREADVIEW ) CORE::core_set_command( "switch_sidebar", URL_HISTTHREADVIEW );
             break;

         case 3:
             if( get_url() != URL_HISTBOARDVIEW ) CORE::core_set_command( "switch_sidebar", URL_HISTBOARDVIEW );
             break;

         case 4:
             if( get_url() != URL_HISTCLOSEVIEW ) CORE::core_set_command( "switch_sidebar", URL_HISTCLOSEVIEW );
             break;

         case 5:
             if( get_url() != URL_HISTCLOSEBOARDVIEW ) CORE::core_set_command( "switch_sidebar", URL_HISTCLOSEBOARDVIEW );
             break;

         case 6:
             if( get_url() != URL_HISTCLOSEIMGVIEW ) CORE::core_set_command( "switch_sidebar", URL_HISTCLOSEIMGVIEW );
             break;
     }
}


#ifndef USE_GTKMM4
bool BBSListToolBar::slot_scroll_event( GdkEventScroll* event )
{
    guint direction = event->direction;

#ifdef _DEBUG
    std::cout << "BBSListToolBar::slot_scroll_event dir = " << direction << std::endl;
#endif

    int page = get_admin()->get_current_page();
    const int tab_nums = get_admin()->get_tab_nums();

    if( direction == GDK_SCROLL_UP ) --page;
    if( direction == GDK_SCROLL_DOWN ) ++page;

    if( page < 0 ) page = tab_nums-1;
    else if( page >= tab_nums ) page = 0;

    slot_toggle( page );

    return true;
}
#endif


void BBSListToolBar::slot_check_update_root()
{
    CORE::core_set_command( "check_update_root", "" );
}


void BBSListToolBar::slot_check_update_open_root()
{
    CORE::core_set_command( "check_update_open_root", "" );
}



////////////////////////////////////////


EditListToolBar::EditListToolBar() :
    SKELETON::ToolBar( nullptr )
{
    EditListToolBar::pack_buttons();
}


//
// ボタンのパッキング
//
// virtual
void EditListToolBar::pack_buttons()
{
    JDLIB::compat::box_append_expand( get_buttonbar(), *get_tool_search( CORE::COMP_SEARCH_BBSLIST ) );
    JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_down_search() );
    JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_up_search() );
    add_search_control_mode( CONTROL::MODE_BBSLIST );

    JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_undo() );
    JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_redo() );
    JDLIB::compat::box_append_shrink( get_buttonbar(), *get_button_close() );

    set_relief();
#ifndef USE_GTKMM4
    show_all_children();
#endif
}
