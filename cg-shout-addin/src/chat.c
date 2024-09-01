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

// Callbacks

static int callback_delay(volatile int *tick)
{
    *tick = 1;
    return TIMER_CONTINUE;
}

static int callback_refresh(char *channel)
{
	char message[200];
	strcpy(message,"REFRESH␝");
	strcat(message,channel);
	usb_fxlink_text(message,0);

	return TIMER_CONTINUE;
}

// create message list and initialize it to empty strings
void create_message_list(char* messages[16],char* pseudos[16],jlabel* pseudos_label[16],jscene* scene)
{
	for(int i=0;i<15;i++)
	{
		messages[i] = (char *)malloc(101 * sizeof(char));
		pseudos[i] = (char *)malloc(101 * sizeof(char));
		strcpy(messages[i],"----------------------------------------------------------------------------------------------------");
		strcpy(pseudos[i],"--------------");
		jwidget *message_widget = jwidget_create(scene);
		jlayout_set_hbox(message_widget)->spacing = 6;
		jlabel *pseudo = jlabel_create(pseudos[i],message_widget);
		jlabel_set_text_color(pseudo,C_RED);
		pseudos_label[i] = pseudo;
		jlabel *content = jlabel_create(messages[i], message_widget);	
		(void) content;
	}
}

char message[1000];
jscene* scene;
jevent e;

void new_message(void)
{
	e.type = USB_NEW_MESSAGE;
	jscene_queue_event(scene,e);
}

int chat(void)
{
	USB_NEW_MESSAGE = j_register_event();
	usb_fxlink_header_t header;
    usb_fxlink_set_notifier(new_message);

	strcpy(message,"<message>");

	scene = jscene_create_fullscreen(NULL);
    jscene_set_mainmenu(scene, false);

	char title_message[200];
	strcpy(title_message,"CG Shout - #hs. Hors-sujet (mais modere)   -|-");
	jlabel *title = jlabel_create((char *)title_message, scene);

    jwidget_set_background(title, C_BLACK);
    jlabel_set_text_color(title, C_WHITE);
    jwidget_set_stretch(title, 1, 0, false);
    jwidget_set_padding(title, 3, 6, 3, 6);


    jlayout_set_vbox(scene)->spacing = 3;

    char* messages[16];
	char* pseudos[16];
	jlabel* pseudos_label[16];
    create_message_list(messages,pseudos,pseudos_label,scene);

	jinput *message_input = jinput_create("> ", 255, scene);
	jwidget_set_border(message_input, J_BORDER_SOLID, C_BLACK, 2);
	jwidget_set_stretch(message_input,1,0,false);

    // wait to avoid inteferences with authentification
	static volatile int tick = 0;
	int t = timer_configure(TIMER_ANY, 200000,
		GINT_CALL(callback_delay, &tick));
	timer_start(t);
	while(!tick) sleep();
	timer_stop(t);

    // current channel
	char channel[9];
	strcpy(channel,"hs");

	callback_refresh(channel);

	int t_refresh = timer_configure(TIMER_ANY,5000000,GINT_CALL(callback_refresh,channel));
	timer_start(t_refresh);

	jscene_show_and_focus(scene,message_input);

    int key = 0;
	bool exit = false;
	while(!exit)
	{
		jevent ev = jscene_run(scene);

		if(ev.type==JSCENE_PAINT)
		{
			dclear(C_WHITE);
        	jscene_render(scene);
        	dupdate();
		}
		
		if(ev.type == USB_NEW_MESSAGE && usb_fxlink_handle_messages(&header))
		{
			usb_read_sync(usb_ff_bulk_input(), &message, header.size, false);
			message[header.size] = '\0';

            // slice the message with group separator and tokenize it
    		char* token = strtok(message, "␝");
			int msg_number = 0;
    		while (token != NULL) {
				int i = 0;
				char message_array[100];
				char* message = message_array;
				strcpy(message,token);

                // read the first 4 color bytes                
				char color_hex[5];
				for(int j=0;j<4;j++)
				{
					color_hex[j] = *message;
					message++;
				}
				color_hex[4] = '\0';
				uint16_t color = (uint16_t)strtol(color_hex, NULL, 16);
                jlabel_set_text_color(pseudos_label[msg_number],color);

                // read pseudo
    			while (*message != 0x1F && *message != '\0') {
        			pseudos[msg_number][i] = *message;
        			message++;
        			i++;
    			}
    			pseudos[msg_number][i] = '\0';

                // read message
    			if (*message == 0x1F) {
        			message++;
    			}

    			strcpy(messages[msg_number], message);
        		token = strtok(NULL, "␝");

				msg_number++;
    		}
            // send JSCENE_PAINT event to refresh screen
			e.type = JSCENE_PAINT;
			jscene_queue_event(scene,e);
		}

		if(ev.type==JINPUT_VALIDATED)
		{
            // read message and send it with POST command
			char *post_message;
            char const *str = jinput_value(message_input);
			post_message = (char *)str;
			char message[200];
			strcpy(message,"POST␝");
			strcat(message,post_message);
			strcat(message,"␝");
			strcat(message,channel);
			usb_fxlink_text(message,0);
			jinput_clear(message_input);

			// wait to avoid interferences
			static volatile int tick = 0;
			int t = timer_configure(TIMER_ANY, 200000,
				GINT_CALL(callback_delay, &tick));
			timer_start(t);
			while(!tick) sleep();
			timer_stop(t);

			callback_refresh(channel);
		}
		if(ev.type==JINPUT_CANCELED)
		{
			exit = true;
		}

        // read keys events

		if(ev.type != JSCENE_KEY || ev.key.type == KEYEV_UP) continue;
        key = ev.key.key;

		if(key == KEY_F1)
		{
			strcpy(channel,"annonces");
			strcpy(title_message,"CG Shout - #annonces. Faible trafic        |--");


			jinput_clear(message_input);
			callback_refresh(channel);
		}
		if(key == KEY_F2)
		{
			strcpy(channel,"hs");
			strcpy(title_message,"CG Shout - #hs. Hors-sujet (mais modere)   -|-");
			
			jinput_clear(message_input);
			callback_refresh(channel);
		}
		if(key == KEY_F3)
		{
			strcpy(channel,"projets");
			strcpy(title_message,"CG Shout - #projets. Programmation/dev     --|");
			
			jinput_clear(message_input);
			callback_refresh(channel);
		}

	}


    // exit safely
	timer_stop(t_refresh);
	for(int i=0;i<15;i++)
	{
		free(messages[i]);
		free(pseudos[i]);
		
	}
	return 1;
}
