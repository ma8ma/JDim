// ライセンス: GPL2

//#define _DEBUG
#include "jddebug.h"

#include "maintoolbar.h"

#include "config/globalconf.h"

#include "icons/iconmanager.h"

#include "control/controlutil.h"
#include "control/controlid.h"

#include "jdlib/gtk_compat.h"

#include "session.h"
#include "global.h"

using namespace CORE;


MainToolBar::MainToolBar()
    : SKELETON::ToolBar( nullptr )
    , m_button_go( ICON::GO )

    , m_button_bbslist( ICON::BBSLISTVIEW )
    , m_button_favorite( ICON::FAVORITEVIEW )
    , m_button_hist( ICON::HISTVIEW )
    , m_button_hist_board( ICON::HIST_BOARDVIEW )
    , m_button_hist_close( ICON::HIST_CLOSEVIEW )
    , m_button_hist_closeboard( ICON::HIST_CLOSEBOARDVIEW )
    , m_button_hist_closeimg( ICON::HIST_CLOSEIMGVIEW )

    , m_button_board( ICON::BOARDVIEW )

    , m_button_thread( ICON::ARTICLEVIEW )

    , m_button_image( ICON::IMAGEVIEW )
{
    m_entry_url.set_hexpand( true );
    m_entry_url.set_halign( JDLIB::compat::Align::FILL );

    set_tooltip( m_button_go, ITEM_NAME_GO );

    set_tooltip( m_button_bbslist, std::string( ITEM_NAME_BBSLISTVIEW )
                 + "\n\nお気に入りに切替え " + CONTROL::get_str_motions( CONTROL::TabRight ) );
    set_tooltip( m_button_favorite, std::string( ITEM_NAME_FAVORITEVIEW )
                 + "\n\n板一覧に切替え " + CONTROL::get_str_motions( CONTROL::TabLeft ) );
    set_tooltip( m_button_hist, std::string( ITEM_NAME_HISTVIEW ) );
    set_tooltip( m_button_hist_board, std::string( ITEM_NAME_HIST_BOARDVIEW ) );
    set_tooltip( m_button_hist_close, std::string( ITEM_NAME_HIST_CLOSEVIEW ) );
    set_tooltip( m_button_hist_closeboard, std::string( ITEM_NAME_HIST_CLOSEBOARDVIEW ) );
    set_tooltip( m_button_hist_closeimg, std::string( ITEM_NAME_HIST_CLOSEIMGVIEW ) );

    set_tooltip( m_button_board, std::string( ITEM_NAME_BOARDVIEW )
                 + "\n\n" + CONTROL::get_label_motions( CONTROL::ToggleArticle ) );

    set_tooltip( m_button_thread, std::string( ITEM_NAME_ARTICLEVIEW )
                 + "\n\n" + CONTROL::get_label_motions( CONTROL::ToggleArticle ) );

    set_tooltip( m_button_image, std::string( ITEM_NAME_IMAGEVIEW )
                 + "\n\nスレビューに切替 "
                 + CONTROL::get_str_motions( CONTROL::ToggleArticle ) + " , " + CONTROL::get_str_motions( CONTROL::Left ) );

    MainToolBar::pack_buttons();
}


MainToolBar::~MainToolBar() noexcept = default;


/**
 * @brief ボタンのアイコンを再読み込み
 */
void MainToolBar::reload_ui_icon()
{
    SKELETON::ToolBar::reload_ui_icon();

    set_button_icon( &m_button_go, ICON::GO );
}


// ボタンのパッキング
// virtual
void MainToolBar::pack_buttons()
{
    int num = 0;
    for(;;){
        int item = SESSION::get_item_main_toolbar( num );
        if( item == ITEM_END ) break;
        switch( item ){

            case ITEM_BBSLISTVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_bbslist );
                break;

            case ITEM_FAVORITEVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_favorite );
                break;

            case ITEM_HISTVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_hist );
                break;

            case ITEM_HIST_BOARDVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_hist_board );
                break;

            case ITEM_HIST_CLOSEVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_hist_close );
                break;

            case ITEM_HIST_CLOSEBOARDVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_hist_closeboard );
                break;

            case ITEM_HIST_CLOSEIMGVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_hist_closeimg );
                break;

            case ITEM_BOARDVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_board );
                break;

            case ITEM_ARTICLEVIEW:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_thread );
                break;

            case ITEM_IMAGEVIEW:
                if( CONFIG::get_use_image_view() ) JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_image );
                break;

            case ITEM_URL:
                JDLIB::compat::box_append_expand( get_buttonbar(), m_entry_url );
                break;

            case ITEM_GO:
                JDLIB::compat::box_append_shrink( get_buttonbar(), m_button_go );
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
