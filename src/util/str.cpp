#include "str.h"

#include <cstring>
#include <cctype>

#define CAP_MAX_LEN 512

void capitalise(char* str, int len) {
	snprintf(str, len, "%s", tmp_caps(str)); // JK: Feature Localiser
}

char _tmp_caps[CAP_MAX_LEN];

const char* tmp_caps(const char* str) {
	int i = 0;
	int max_len = (int)strnlen(str, CAP_MAX_LEN - 1);

	// JK: Feature Localiser: Enables upper-casing Latin 1 characters for UTF-8
	while (i < max_len && str[i] != '\0') {
		unsigned char c = (unsigned char)str[i];

		if (c < 0x80) {
			// Standard ASCII
			_tmp_caps[i] = (char)toupper(c);
			i += 1;
		}
		else if (c == 0xC3 && (i + 1 < max_len)) {
			// 2-byte UTF-8 accented letters
			unsigned char c_next = (unsigned char)str[i + 1];
			_tmp_caps[i] = str[i];
			if (c_next >= 0xA0 && c_next <= 0xBE && c_next != 0xB7) {
				_tmp_caps[i + 1] = (char)(c_next - 32);
			} else {
				_tmp_caps[i + 1] = str[i + 1];
			}
			i += 2;
		}
		else {
			// Keep other UTF-8 chars untouched
			_tmp_caps[i] = str[i];
			i += 1;
		}
	}

	_tmp_caps[i] = '\0';
	return (const char*)(&_tmp_caps);
}

char _tmp_utf8[TEXT_LEN_MAX];

// JK: Feature Localiser: Temporary helper function to convert 'old' extended ASCII into UTF-8
//                        to keep compatibility with older save games
const char* ensure_utf8(const char* str) {
	int i = 0; // Read index
	int out = 0; // Write index

	while (str[i] != '\0' && out < TEXT_LEN_MAX - 4) {
		unsigned char c = (unsigned char)str[i];

		if (c < 0x80) {
			// JK: Standard ASCII
			_tmp_utf8[out++] = str[i++];
		}
		else if ((c & 0xE0) == 0xC0 &&
				 (((unsigned char)str[i + 1] & 0xC0) == 0x80)) {
			// JK Already valid 2-byte UTF-8
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
		}
		else if ((c & 0xF0) == 0xE0 &&
				 (((unsigned char)str[i + 1] & 0xC0) == 0x80) &&
				 (((unsigned char)str[i + 2] & 0xC0) == 0x80)) {
			// JK: Already valid 3-byte UTF-8
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
		}
		else if ((c & 0xF8) == 0xF0 &&
				 (((unsigned char)str[i + 1] & 0xC0) == 0x80) &&
				 (((unsigned char)str[i + 2] & 0xC0) == 0x80) &&
				 (((unsigned char)str[i + 3] & 0xC0) == 0x80)) {
			// JK: Already valid 4-byte UTF-8
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
			_tmp_utf8[out++] = str[i++];
		}
		else {
			// JK: 'Legacy' Latin-1 byte (0x80 - 0xFF) -> Convert to 2-byte UTF-8
			_tmp_utf8[out++] = (char)(0xC0 | (c >> 6));
			_tmp_utf8[out++] = (char)(0x80 | (c & 0x3F));
			i++;
		}
	}

	_tmp_utf8[out] = '\0';
	return _tmp_utf8;
}


Localiser loc_text; // JK: Feature Localiser

// JK: Helper to set the strings
void Localiser::set_key(LocKey key, const std::string& text) {
	int index = (int)key;
	texts[index] = text;
}

// JK: Load (so far: write) text strings
void Localiser::load_strings(TextLanguage language) {
	if (language == lang_de) {
		set_key(LocKey::comm_vessel_noid,                  "Mylord![br]Wir sind gekommen, um Ihre Mega Credit zu stehlen und ein paar Ihrer hübschen Transportschiffe auszuleihen. Also los, an die Waffen!");
		set_key(LocKey::comm_vessel_guildpatrol_violation, "Dies ist ein Patrouillenflug der Raumgilde.[br]Sie haben gegen Raumgilden-Gesetze verstoßen. Bitte werden Sie vorstellig beim Infobot im Gilden-Hauptquartier.");
		set_key(LocKey::comm_vessel_guildpatrol_clean,     "Dies ist ein Patrouillenflug der Raumgilde.[br]Gute Reise, Raumflotte!");
		set_key(LocKey::comm_vessel_trading,               "Mylord![br]Bitte verzeihen Sie die Störung Ihres Fluges. Wir wünschen eine ereignislose Weiterreise!");
		set_key(LocKey::comm_vessel_tradingconvoy,         "Unser Handelskonvoi würde sich sehr freuen, wenn Sie uns passieren ließen.");
		set_key(LocKey::comm_vessel_travelling,            "Hallo Raumflotte![br]Dies ist ein privates Reiseshuttle von InterSpace Inc. Es erfüllt alle Lizenzen und Berechtigungen und führt keine verbotenen Waren mit sich. Von daher würden wir uns freuen, wenn wir den Flug fortsetzen könnten.");
		set_key(LocKey::comm_vessel_science,               "Dies ist ein unabhängiges Wissenschaftsschiff. Bitte setzen Sie Ihren Flug fort; wir werden Sie nicht aufhalten.");
		set_key(LocKey::comm_vessel_mining,                "Was wollen Sie, Mylord? Dieses Minenschiff ist auf einer registrierten Flugroute. Sie haben bestimmt nichts dagegen, dass wir die Reise fortsetzen.");
		set_key(LocKey::comm_vessel_religious,             "PREISET DIE SCHÖPFUNG![br]Dieses WUNDERVOLLE Universum wurde von einem BEWUSSTSEIN erschaffen! Es ist unsere MISSION, diesem mächtigen Geschöpf zu dienen! Und so sind wir Missionare mit der Aufgabe, ALLE LEBENDEN KREATUREN davon zu überzeugen, an die SCHÖPFUNG ZU GLAUBEN! Also HELFT UNS! Seid unsere Gefährten auf dem GLORREICHEN PFAD, seid unsere Freunde und Verbündeten auf dem WEG DES GLÜCKES! Preiset die Schöpfung!");
	} else {
		// English is always fallback
		set_key(LocKey::comm_vessel_noid,                  "Mylord![br]We have come to rob your Mega Credits and borrow some of your pretty transport ships! So prepare for a little fight!");
		set_key(LocKey::comm_vessel_guildpatrol_violation, "This is a Space Guild Patrol Flight.[br]You are in violation of Space Guild law. Please report to the infobot in the Guild Headquarters.");
		set_key(LocKey::comm_vessel_guildpatrol_clean,     "This is a Space Guild Patrol Flight.[br]Have a nice day, space fleet.");
		set_key(LocKey::comm_vessel_trading,               "Mylord![br]We are very sorry to disturb your flight. You shall move on with our best wishes!");
		set_key(LocKey::comm_vessel_tradingconvoy,         "Our trading convoy would be glad if you let us pass.");
		set_key(LocKey::comm_vessel_travelling,            "Hello space fleet![br]This is a private travelling shuttle of InterSpace Inc. It is fully licensed and carries no prohibited cargo. We would be glad if you allowed us to continue our flight.");
		set_key(LocKey::comm_vessel_science,               "This is an independent scientific ship. Please continue your flight; we will not interfere.");
		set_key(LocKey::comm_vessel_mining,                "What do you want, Mylord? This mining vessel is on a registered flight. I hope you do not complain if we move on.");
		set_key(LocKey::comm_vessel_religious,             "PRAISE THE ALMIGHTY![br]There is a FORCE that has created this WONDERFUL universe! It is our MISSION to serve this mighty being! So we are missionaries with the task to convince ALL LIVING CREATURES to BELIEVE in the Almighty! SO HELP US! Be our fellow on the PATH OF GLORY, be our friend and our ally on the WAY OF HAPPINESS! Praise the Almighty!");
	}
}

const char* Localiser::get(LocKey key) const {
	int index = (int)key;
	return texts[index].c_str();
}
