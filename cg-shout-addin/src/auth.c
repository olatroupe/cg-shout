#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>
#include <gint/cpu.h>
#include <gint/timer.h>
#include <gint/clock.h>

#include <justui/jscene.h>
#include <justui/jlabel.h>
#include <justui/jfkeys.h>
#include <justui/jinput.h>
#include <justui/jfileselect.h>
#include <justui/jpainted.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <gint/usb.h>
#include <gint/usb-ff-bulk.h>

#include "auth.h"
#include "usb.h"
#include "chat.h"


jevent e_response;
jscene * scene_auth;

void auth_response(void)
{
	e_response.type = USB_NEW_MESSAGE;
	jscene_queue_event(scene_auth,e_response);
}

int auth(void)
{

	usb_fxlink_header_t header;
	USB_NEW_MESSAGE = j_register_event();
	usb_fxlink_set_notifier(auth_response);

	char user[12] = "USER";
	char pass[12] = "PASS";
	char* username = user;
	char* password = pass;
	bool has_username = false;


	scene_auth = jscene_create_fullscreen(NULL);
	jlabel *title = jlabel_create("CG Shout - Authentication", scene_auth);
    jscene_set_mainmenu(scene_auth, false);

    jwidget_set_background(title, C_BLACK);
    jlabel_set_text_color(title, C_WHITE);
    jwidget_set_stretch(title, 1, 0, false);
    jwidget_set_padding(title, 3, 6, 3, 6);

    jlayout_set_vbox(scene_auth)->spacing = 3;

	jinput *username_input = jinput_create("Username : ", 12, scene_auth);
	jinput *password_input = jinput_create("Password : ", 12, scene_auth);
	jwidget_set_stretch(username_input,1,0,false);
	jwidget_set_stretch(password_input,1,0,false);

	jlabel* error = jlabel_create("Error : invalid username and/or password",scene_auth);
	jlabel_set_text_color(error,C_RED);
	jwidget_set_visible(error,false);

	jscene_show_and_focus(scene_auth,username_input);

	bool exit = false;
	while(!exit)
	{
        jevent e = jscene_run(scene_auth);

        if(e.type == JSCENE_PAINT)
		{
            dclear(C_WHITE);
            jscene_render(scene_auth);
            dupdate();
        }

		if(e.type == USB_NEW_MESSAGE && usb_fxlink_handle_messages(&header))
		{
			char response[15];
			usb_read_sync(usb_ff_bulk_input(), &response, header.size, false);
			response[header.size] = '\0';

			if(strcmp("AUTH_OK",response) == 0)
			{
				exit = true;
			}
			else
			{
				// reset input and show error

				jinput_clear(username_input);
				jinput_clear(password_input);
				jwidget_set_visible(error,true);

				jscene_show_and_focus(scene_auth,username_input);
				has_username = false;
			}
		}

        if(e.type == JINPUT_VALIDATED)
		{
			if(!has_username)
			{
				// read username and focus password
            	char const *str = jinput_value(username_input);
				username = (char *)str;
				jscene_show_and_focus(scene_auth,password_input);
				has_username = true;
			}
			else
			{
				// read password and send auth message
            	char const *str = jinput_value(password_input);
				password = (char *)str;
				char message[200];
				strcpy(message,"AUTH␝");
				strcat(message,username);
				strcat(message,"␝");
				strcat(message,password);
				strcat(message,"␝");
				strcat(message,"AUTH_END");
				usb_fxlink_text(message,0);
			}

        }

	}
	
	return 1;
}