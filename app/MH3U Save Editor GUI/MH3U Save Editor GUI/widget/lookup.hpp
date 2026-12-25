#ifndef MH3U_LOOKUP_HPP
#define MH3U_LOOKUP_HPP

#include "main.hpp"

#include <QString>

namespace MH3U_Lookup
{
inline const dataset_t *nonNull(const dataset_t *ds)
{
    static const dataset_t kEmpty;
    return ds ? ds : &kEmpty;
}

inline QString datasetName(const dataset_t *ds, uint32_t id)
{
    if (!ds || id == 0)
        return QString();
    for (uint32_t i = 0; i < ds->size(); ++i)
    {
        if (ds->at(i).count == id)
            return QString::fromUtf8(ds->at(i).identifier.c_str());
    }
    return QString::number(id);
}

inline QString itemTooltip(uint16_t id)
{
    if (id == 0)
        return QStringLiteral("(空)");
    return QStringLiteral("道具 ID：%1\n%2").arg(id).arg(datasetName(MH3U_DS::items(), id));
}

inline QString equipmentName(const equipment_t &equipment)
{
    const uint8_t type = equipment[0];
    if (type == MH3U_Type::NoneType)
        return QStringLiteral("(空)");

    const QString typeName = datasetName(MH3U_DS::equipmentTypes(), type);
    const uint16_t identifier = (uint16_t)(equipment[2] + equipment[3] * 0x100);

    const dataset_t *ds = NULL;
    switch ((equipment_type_e) type)
    {
        case MH3U_Type::ChestType: ds = MH3U_DS::chestArmors(); break;
        case MH3U_Type::ArmsType: ds = MH3U_DS::armsArmors(); break;
        case MH3U_Type::WaistType: ds = MH3U_DS::waistArmors(); break;
        case MH3U_Type::LegsType: ds = MH3U_DS::legsArmors(); break;
        case MH3U_Type::HeadType: ds = MH3U_DS::headArmors(); break;
        case MH3U_Type::CharmType: ds = MH3U_DS::charms(); break;
        case MH3U_Type::GSType: ds = MH3U_DS::gsWeapons(); break;
        case MH3U_Type::SNSType: ds = MH3U_DS::snsWeapons(); break;
        case MH3U_Type::HType: ds = MH3U_DS::hWeapons(); break;
        case MH3U_Type::LType: ds = MH3U_DS::lWeapons(); break;
        case MH3U_Type::HBGType: ds = MH3U_DS::hbgWeapons(); break;
        case MH3U_Type::LBGType: ds = MH3U_DS::lbgWeapons(); break;
        case MH3U_Type::LSType: ds = MH3U_DS::lsWeapons(); break;
        case MH3U_Type::SAType: ds = MH3U_DS::saWeapons(); break;
        case MH3U_Type::GLType: ds = MH3U_DS::glWeapons(); break;
        case MH3U_Type::BowType: ds = MH3U_DS::bowWeapons(); break;
        case MH3U_Type::DBType: ds = MH3U_DS::dbWeapons(); break;
        case MH3U_Type::HHType: ds = MH3U_DS::hhWeapons(); break;
        default: ds = NULL; break;
    }

    QString name = ds ? datasetName(ds, identifier) : QString::number(identifier);
    if (name.isEmpty())
        name = QStringLiteral("(无)");
    return QStringLiteral("%1 · %2").arg(typeName, name);
}

inline QString equipmentTooltip(const equipment_t &equipment)
{
    const uint16_t id = (uint16_t)(equipment[2] + equipment[3] * 0x100);
    return QStringLiteral("装备 ID：%1\n%2").arg(id).arg(equipmentName(equipment));
}
} // namespace MH3U_Lookup

#endif // MH3U_LOOKUP_HPP
