#include "mh3u_ds.hpp"
#include "mh3u_se.hpp"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

int main()
{
    if (!MH3U_DS::readData(LANG_ZH))
    {
        std::cerr << "ERROR: MH3U_DS::readData(LANG_ZH) failed\n";
        return 1;
    }

    const struct {
        const char* name;
        const dataset_t* ds;
        size_t expected;
    } checks[] = {
        {"items", MH3U_DS::items(), 1532},
        {"skills", MH3U_DS::skills(), 126},
        {"jewels", MH3U_DS::jewels(), 202},
        {"equipment_types", MH3U_DS::equipmentTypes(), 19},
        {"charms", MH3U_DS::charms(), 10},
        {"gs_weapons", MH3U_DS::gsWeapons(), 138},
        {"sns_weapons", MH3U_DS::snsWeapons(), 141},
        {"h_weapons", MH3U_DS::hWeapons(), 135},
        {"l_weapons", MH3U_DS::lWeapons(), 147},
        {"hbg_weapons", MH3U_DS::hbgWeapons(), 92},
        {"lbg_weapons", MH3U_DS::lbgWeapons(), 96},
        {"ls_weapons", MH3U_DS::lsWeapons(), 117},
        {"sa_weapons", MH3U_DS::saWeapons(), 115},
        {"gl_weapons", MH3U_DS::glWeapons(), 118},
        {"bow_weapons", MH3U_DS::bowWeapons(), 116},
        {"db_weapons", MH3U_DS::dbWeapons(), 126},
        {"hh_weapons", MH3U_DS::hhWeapons(), 103},
        {"chest_armors", MH3U_DS::chestArmors(), 381},
        {"arms_armors", MH3U_DS::armsArmors(), 356},
        {"waist_armors", MH3U_DS::waistArmors(), 370},
        {"legs_armors", MH3U_DS::legsArmors(), 376},
        {"head_armors", MH3U_DS::headArmors(), 379},
    };

    for (const auto& c : checks)
    {
        if (!c.ds || c.ds->size() != c.expected)
        {
            std::cerr << "ERROR: dataset " << c.name << " size mismatch\n";
            return 2;
        }
    }

    if (MH3U_DS::equipmentTypes()->at(11).identifier != "")
    {
        std::cerr << "ERROR: equipment_types line 12 blank slot mismatch\n";
        return 3;
    }
    if (MH3U_DS::equipmentTypes()->at(6).identifier != "大剑")
    {
        std::cerr << "ERROR: equipment_types Chinese text mismatch\n";
        return 4;
    }

    const std::string dir = "/tmp/mh3u_zh_test_dir";
    std::filesystem::create_directories(std::filesystem::u8path(dir));

    save_buffer_t raw;
    memset(raw, 0, sizeof(raw));
    raw[SEX_OFFSET] = 1;
    raw[FACE_OFFSET] = 2;
    raw[HAIR_OFFSET] = 3;
    const char* name = "猎人A";
    memcpy(raw + NAME_OFFSET, name, strlen(name));
    const uint32_t money = 123456;
    memcpy(raw + MONEY_OFFSET, &money, sizeof(money));
    raw[VOICE_OFFSET] = 4;
    const item_t item{2, 9};
    memcpy(raw + INVENTORY_OFFSET, &item, sizeof(item));
    const uint32_t moga = 99999;
    memcpy(raw + MOGAPOINT_OFFSET, &moga, sizeof(moga));
    const uint8_t eq[EQUIPMENT_SIZE] = {14, 1, 3, 0, 5, 10, 20, 30, 0, 0, 0, 0, 0, 0, 7, 8};
    memcpy(raw + BOX_OFFSET, eq, EQUIPMENT_SIZE);

    const std::string inPath = dir + "/user1";
    {
        std::ofstream f(std::filesystem::u8path(inPath), std::ios::binary);
        f.write(reinterpret_cast<const char*>(raw), SAVEFILE_SIZE);
    }

    MH3U_SE se;
    if (!se.load(inPath) || !se.loaded())
    {
        std::cerr << "ERROR: load failed\n";
        return 5;
    }
    if (se.savedata->money != 123456 || se.savedata->mogapoint != 99999 ||
        se.savedata->inventory[0][0].id != 2 || se.savedata->inventory[0][0].count != 9 ||
        memcmp(se.savedata->name, name, strlen(name)) != 0)
    {
        std::cerr << "ERROR: parsed fields mismatch\n";
        return 6;
    }

    se.savedata->money = 777777;
    const std::string outPath = dir + "/user1_modified";
    if (!se.save(outPath))
    {
        std::cerr << "ERROR: save failed\n";
        return 7;
    }

    MH3U_SE se2;
    if (!se2.load(outPath) || se2.savedata->money != 777777 ||
        se2.savedata->box[0][0][14] != 7 || se2.savedata->box[0][0][15] != 8)
    {
        std::cerr << "ERROR: reload verification failed\n";
        return 8;
    }

    MH3U_DS::deleteData();
    std::cout << "CORE TESTS PASSED\n";
    return 0;
}
