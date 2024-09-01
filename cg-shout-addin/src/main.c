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

int main(void)
{
	dclear(C_WHITE);
	dprint(1,1,C_BLACK,"Waiting for connection to computer...");
	dupdate();

	usb_interface_t const *interfaces[] = { &usb_ff_bulk, NULL };
	usb_open(interfaces, GINT_CALL_NULL);
	while(!usb_is_open()) sleep();

	auth();
	chat();

	usb_close();
}