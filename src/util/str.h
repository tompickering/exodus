#ifndef GUARD_UTIL_STR_H
#define GUARD_UTIL_STR_H

#define INPUT_CAP(t, w) { \
    int overfill = draw_manager.calc_text_overfill(w, Font::Default, t); \
    if (overfill > 0) { \
        input_manager.input_text_overfill(overfill); \
    } \
}

#define TEXT_LEN_MAX 4096    // JK: Text Wrap update, Feature Localiser

#include <string>            // JK: Feature Localiser

void capitalise(char*, int);
const char* tmp_caps(const char*);
const char* ensure_utf8(const char* str); // JK: Feature Localiser

enum LocKey {                             // JK: Feature Localiser
	comm_vessel_noid,
	comm_vessel_guildpatrol_clean,
	comm_vessel_guildpatrol_violation,
	comm_vessel_trading,
	comm_vessel_tradingconvoy,
	comm_vessel_travelling,
	comm_vessel_science,
	comm_vessel_mining,
	comm_vessel_religious,
	COUNT
};

enum TextLanguage {
	lang_en,
	lang_de,
};

class Localiser {
	std::string texts[(int)LocKey::COUNT];
	void set_key(LocKey key, const std::string& text);
public:
	void load_strings(TextLanguage language);
	const char* get(LocKey key) const;
};

extern Localiser loc_text;


#endif
