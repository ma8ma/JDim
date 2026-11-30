// ライセンス: GPL2

#ifndef _EDITVIEWDIALOG_H
#define _EDITVIEWDIALOG_H

#include <glib/gi18n.h>
#include <gtkmm.h>

#include "editview.h"

#include "jdlib/gtk_compat.h"

namespace SKELETON
{
    class EditViewDialog : public Gtk::Dialog
    {
        SKELETON::EditView m_edit;

      public:

        EditViewDialog( const std::string& str, const std::string& title,
                        bool editable ){
            
            m_edit.set_text( str );
            m_edit.set_editable( editable );

            add_button( g_dgettext( GTK_DOMAIN, "_OK" ), JDLIB::compat::ResponseType::OK );
            JDLIB::compat::box_append_expand( *get_content_area(), m_edit );
            set_title( title );
#ifndef USE_GTKMM4
            show_all_children();
#endif

        }

    };
}

#endif
