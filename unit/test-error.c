// SPDX-License-Identifier: GPL-2.0-or-later
/* BlueZ - Bluetooth protocol stack for Linux */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <errno.h>
#include <glib.h>

#include "src/error.h"

struct error_case {
	int err;
	const char *text;
};

static void check_bredr_error(gconstpointer data)
{
	const struct error_case *test = data;
	DBusMessage *call;
	DBusMessage *reply;
	const char *text = NULL;

	call = dbus_message_new_method_call("org.bluez",
				"/org/bluez/hci0/dev_00_11_22_33_44_55",
				"org.bluez.Device1", "ConnectProfile");
	g_assert_nonnull(call);
	dbus_message_set_serial(call, 1);

	reply = btd_error_bredr_errno(call, -test->err);
	g_assert_nonnull(reply);
	g_assert_cmpstr(dbus_message_get_error_name(reply), ==,
						"org.bluez.Error.Failed");
	g_assert_true(dbus_message_get_args(reply, NULL,
				DBUS_TYPE_STRING, &text, DBUS_TYPE_INVALID));
	g_assert_cmpstr(text, ==, test->text);

	dbus_message_unref(reply);
	dbus_message_unref(call);
}

int main(int argc, char *argv[])
{
	static const struct error_case access = {
		EACCES, "br-connection-access-denied",
	};
	static const struct error_case key = {
		EBADE, "br-connection-key-missing",
	};
	static const struct error_case timeout = {
		ETIMEDOUT, "br-connection-timeout",
	};
	static const struct error_case unknown = {
		ENOSYS, "br-connection-unknown",
	};

	g_test_init(&argc, &argv, NULL);
	g_test_add_data_func("/error/bredr/access-denied", &access,
							check_bredr_error);
	g_test_add_data_func("/error/bredr/key-missing", &key,
							check_bredr_error);
	g_test_add_data_func("/error/bredr/timeout", &timeout,
							check_bredr_error);
	g_test_add_data_func("/error/bredr/unknown", &unknown,
							check_bredr_error);

	return g_test_run();
}
