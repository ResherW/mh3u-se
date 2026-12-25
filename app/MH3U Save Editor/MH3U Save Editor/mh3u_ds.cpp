#include "mh3u_ds.hpp"

#include <filesystem>

lang_t MH3U_DS::_lang = LANG_NONE;

dataset_t* MH3U_DS::_faces = NULL;
dataset_t* MH3U_DS::_hairs = NULL;
dataset_t* MH3U_DS::_sexs = NULL;
dataset_t* MH3U_DS::_voices = NULL;
dataset_t* MH3U_DS::_items = NULL;
dataset_t* MH3U_DS::_skills = NULL;
dataset_t* MH3U_DS::_jewels = NULL;

dataset_t* MH3U_DS::_equipmentTypes = NULL;
dataset_t* MH3U_DS::_chestArmors = NULL;
dataset_t* MH3U_DS::_armsArmors = NULL;
dataset_t* MH3U_DS::_waistArmors = NULL;
dataset_t* MH3U_DS::_legsArmors = NULL;
dataset_t* MH3U_DS::_headArmors = NULL;
dataset_t* MH3U_DS::_charms = NULL;
dataset_t* MH3U_DS::_gsWeapons = NULL;
dataset_t* MH3U_DS::_snsWeapons = NULL;
dataset_t* MH3U_DS::_hWeapons = NULL;
dataset_t* MH3U_DS::_lWeapons = NULL;
dataset_t* MH3U_DS::_hbgWeapons = NULL;
dataset_t* MH3U_DS::_lbgWeapons = NULL;
dataset_t* MH3U_DS::_lsWeapons = NULL;
dataset_t* MH3U_DS::_saWeapons = NULL;
dataset_t* MH3U_DS::_glWeapons = NULL;
dataset_t* MH3U_DS::_bowWeapons = NULL;
dataset_t* MH3U_DS::_dbWeapons = NULL;
dataset_t* MH3U_DS::_hhWeapons = NULL;


bool MH3U_DS::readData(const lang_t lang)
{
	if (lang == MH3U_DS::_lang || lang == LANG_NONE) return false;

	const std::string folder = MH3U_DS::folderLang(lang);
	if (folder.empty()) return false;

	// Load every table into fresh storage first. The previous datasets stay
	// intact if any file is missing or unreadable, so a failed language switch
	// can never leave NULL dataset pointers behind in the GUI.
	struct table_entry_t
	{
		dataset_t **slot;
		const char *name;
	};
	const table_entry_t tables[] =
	{
		// Character
		{ &MH3U_DS::_faces, "faces" },
		{ &MH3U_DS::_hairs, "hairs" },
		{ &MH3U_DS::_sexs, "sexs" },
		{ &MH3U_DS::_voices, "voices" },
		// Items Id
		{ &MH3U_DS::_items, "items" },
		// In-data
		{ &MH3U_DS::_skills, "skills" },
		{ &MH3U_DS::_jewels, "jewels" },
		// Equipment types
		{ &MH3U_DS::_equipmentTypes, "equipment_types" },
		{ &MH3U_DS::_chestArmors, "chest_armors" },
		{ &MH3U_DS::_armsArmors, "arms_armors" },
		{ &MH3U_DS::_waistArmors, "waist_armors" },
		{ &MH3U_DS::_legsArmors, "legs_armors" },
		{ &MH3U_DS::_headArmors, "head_armors" },
		{ &MH3U_DS::_charms, "charms" },
		{ &MH3U_DS::_gsWeapons, "gs_weapons" },
		{ &MH3U_DS::_snsWeapons, "sns_weapons" },
		{ &MH3U_DS::_hWeapons, "h_weapons" },
		{ &MH3U_DS::_lWeapons, "l_weapons" },
		{ &MH3U_DS::_hbgWeapons, "hbg_weapons" },
		{ &MH3U_DS::_lbgWeapons, "lbg_weapons" },
		{ &MH3U_DS::_lsWeapons, "ls_weapons" },
		{ &MH3U_DS::_saWeapons, "sa_weapons" },
		{ &MH3U_DS::_glWeapons, "gl_weapons" },
		{ &MH3U_DS::_bowWeapons, "bow_weapons" },
		{ &MH3U_DS::_dbWeapons, "db_weapons" },
		{ &MH3U_DS::_hhWeapons, "hh_weapons" },
	};
	const size_t tableCount = sizeof(tables) / sizeof(tables[0]);

	std::vector<dataset_t *> fresh(tableCount, NULL);
	bool result = true;
	for (size_t i = 0; i < tableCount; ++i)
	{
		fresh[i] = MH3U_DS::readFile("data/" + folder + tables[i].name + ".txt");
		if (fresh[i] == NULL)
			result = false;
	}

	if (!result)
	{
		for (size_t i = 0; i < tableCount; ++i)
			delete fresh[i];
		return false;
	}

	for (size_t i = 0; i < tableCount; ++i)
	{
		delete *tables[i].slot;
		*tables[i].slot = fresh[i];
	}
	MH3U_DS::_lang = lang;

	return true;
}


bool MH3U_DS::deleteData(void)
{
	try
	{
		// Character
		cdelete(MH3U_DS::_faces);
		cdelete(MH3U_DS::_hairs);
		cdelete(MH3U_DS::_sexs);
		cdelete(MH3U_DS::_voices);

		// Items Id
		cdelete(MH3U_DS::_items);

		// In-data
		cdelete(MH3U_DS::_skills);
		cdelete(MH3U_DS::_jewels);

		// Equipment types
		cdelete(MH3U_DS::_equipmentTypes);
		cdelete(MH3U_DS::_chestArmors);
		cdelete(MH3U_DS::_armsArmors);
		cdelete(MH3U_DS::_waistArmors);
		cdelete(MH3U_DS::_legsArmors);
		cdelete(MH3U_DS::_headArmors);
		cdelete(MH3U_DS::_charms);
		cdelete(MH3U_DS::_gsWeapons);
		cdelete(MH3U_DS::_snsWeapons);
		cdelete(MH3U_DS::_hWeapons);
		cdelete(MH3U_DS::_lWeapons);
		cdelete(MH3U_DS::_hbgWeapons);
		cdelete(MH3U_DS::_lbgWeapons);
		cdelete(MH3U_DS::_lsWeapons);
		cdelete(MH3U_DS::_saWeapons);
		cdelete(MH3U_DS::_glWeapons);
		cdelete(MH3U_DS::_bowWeapons);
		cdelete(MH3U_DS::_dbWeapons);
		cdelete(MH3U_DS::_hhWeapons);
		MH3U_DS::_lang = LANG_NONE;
	}
	catch (...)
	{
		return false;
	}

	return true;
}


lang_t MH3U_DS::lang(void)
{
	return (const lang_t) _lang;
}


const dataset_t* MH3U_DS::faces(void)
{
	return _faces;
}
const dataset_t* MH3U_DS::hairs(void)
{
	return _hairs;
}
const dataset_t* MH3U_DS::sexs(void)
{
	return _sexs;
}
const dataset_t* MH3U_DS::voices(void)
{
	return _voices;
}

const dataset_t* MH3U_DS::items(void)
{
	return _items;
}
const dataset_t* MH3U_DS::skills(void)
{
	return _skills;
}
const dataset_t* MH3U_DS::jewels(void)
{
	return _jewels;
}

const dataset_t* MH3U_DS::equipmentTypes(void)
{
	return _equipmentTypes;
}
const dataset_t* MH3U_DS::chestArmors(void)
{
	return _chestArmors;
}
const dataset_t* MH3U_DS::armsArmors(void)
{
	return _armsArmors;
}
const dataset_t* MH3U_DS::waistArmors(void)
{
	return _waistArmors;
}
const dataset_t* MH3U_DS::legsArmors(void)
{
	return _legsArmors;
}
const dataset_t* MH3U_DS::headArmors(void)
{
	return _headArmors;
}
const dataset_t* MH3U_DS::charms(void)
{
	return _charms;
}
const dataset_t* MH3U_DS::gsWeapons(void)
{
	return _gsWeapons;
}
const dataset_t* MH3U_DS::snsWeapons(void)
{
	return _snsWeapons;
}
const dataset_t* MH3U_DS::hWeapons(void)
{
	return _hWeapons;
}
const dataset_t* MH3U_DS::lWeapons(void)
{
	return _lWeapons;
}
const dataset_t* MH3U_DS::hbgWeapons(void)
{
	return _hbgWeapons;
}
const dataset_t* MH3U_DS::lbgWeapons(void)
{
	return _lbgWeapons;
}
const dataset_t* MH3U_DS::lsWeapons(void)
{
	return _lsWeapons;
}
const dataset_t* MH3U_DS::saWeapons(void)
{
	return _saWeapons;
}
const dataset_t* MH3U_DS::glWeapons(void)
{
	return _glWeapons;
}
const dataset_t* MH3U_DS::bowWeapons(void)
{
	return _bowWeapons;
}
const dataset_t* MH3U_DS::dbWeapons(void)
{
	return _dbWeapons;
}
const dataset_t* MH3U_DS::hhWeapons(void)
{
	return _hhWeapons;
}



		/*---------*\
		 | Private |
		\*---------*/


dataset_t* MH3U_DS::readFile(std::string filename)
{
	dataset_t* dataset = NULL;

	try
	{
		std::ifstream fs;
		fs.open(std::filesystem::u8path(filename), std::ifstream::in);

		if (!fs)
		{
			std::cout << "File not found: " << filename << std::endl;
			return NULL;
		}

		dataset = new dataset_t();

		std::string line;
		uint32_t count = 1;
		while (std::getline(fs, line))
		{
			if (!line.empty() && line.back() == '\r')
			{
				line.pop_back();
			}

			dataitem_t dataitem;
			dataitem.identifier = line;
			dataitem.count = count;
			dataset->push_back(dataitem);

			count++;
		}

		fs.close();
		return dataset;
	}
	catch (...)
	{
		delete dataset;
		return NULL;
	}
}


bool MH3U_DS::readFile(dataset_t* &dataset, std::string filename, const lang_t &lang)
{
#ifdef DEBUG
	filename = "H:/Users/Gocario/Documents/Monster Hunter/Monster Hunter 3 Ultimate/data/" + folderLang(lang) + filename + ".txt";
#else
	filename = "data/" + folderLang(lang) + filename + ".txt";
#endif
	delete(dataset);
	dataset = MH3U_DS::readFile(filename);
	return (dataset != NULL);
}


std::string MH3U_DS::folderLang(const lang_t &lang)
{
	switch (lang)
	{
		case LANG_EN:
		{
			return "en/";
		}
		case LANG_FR:
		{
			return "fr/";
		}
		case LANG_ZH:
		{
			return "zh/";
		}
		case LANG_NONE:
		default:
		{
			return "";
		}
	}

}



// Character
bool MH3U_DS::readFaces(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_faces, "faces", lang);
}
bool MH3U_DS::readHairs(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_hairs, "hairs", lang);
}
bool MH3U_DS::readSexs(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_sexs, "sexs", lang);
}
bool MH3U_DS::readVoices(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_voices, "voices", lang);
}


// In-data
bool MH3U_DS::readItems(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_items, "items", lang);
}
bool MH3U_DS::readSkills(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_skills, "skills", lang);
}
bool MH3U_DS::readJewels(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_jewels, "jewels", lang);
}


// Equipment types
bool MH3U_DS::readEquipmentTypes(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_equipmentTypes, "equipment_types", lang);
}

bool MH3U_DS::readChestArmors(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_chestArmors, "chest_armors", lang);
}
bool MH3U_DS::readArmsArmors(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_armsArmors, "arms_armors", lang);
}
bool MH3U_DS::readWaistArmors(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_waistArmors, "waist_armors", lang);
}
bool MH3U_DS::readLegsArmors(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_legsArmors, "legs_armors", lang);
}
bool MH3U_DS::readHeadArmors(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_headArmors, "head_armors", lang);
}

bool MH3U_DS::readCharms(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_charms, "charms", lang);
}

bool MH3U_DS::readGSWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_gsWeapons, "gs_weapons", lang);
}
bool MH3U_DS::readSNSWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_snsWeapons, "sns_weapons", lang);
}
bool MH3U_DS::readHWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_hWeapons, "h_weapons", lang);
}
bool MH3U_DS::readLWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_lWeapons, "l_weapons", lang);
}
bool MH3U_DS::readHBGWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_hbgWeapons, "hbg_weapons", lang);
}
bool MH3U_DS::readLBGWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_lbgWeapons, "lbg_weapons", lang);
}
bool MH3U_DS::readLSWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_lsWeapons, "ls_weapons", lang);
}
bool MH3U_DS::readSAWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_saWeapons, "sa_weapons", lang);
}
bool MH3U_DS::readGLWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_glWeapons, "gl_weapons", lang);
}
bool MH3U_DS::readBOWWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_bowWeapons, "bow_weapons", lang);
}
bool MH3U_DS::readDBWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_dbWeapons, "db_weapons", lang);
}
bool MH3U_DS::readHHWeapons(const lang_t &lang)
{
	return MH3U_DS::readFile(MH3U_DS::_hhWeapons, "hh_weapons", lang);
}
