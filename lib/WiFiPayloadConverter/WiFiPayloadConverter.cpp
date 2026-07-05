#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <sstream>

struct VersionTuple
{
    uint8_t major;
    uint8_t minor;
};

class AttributeBase
{
public:
    virtual std::string toString() const = 0;
};

class AttributeContainer : public AttributeBase
{
public:
    std::map<uint16_t, std::vector<std::vector<uint8_t>>> attributes;

    void addAttribute(uint16_t type, const std::vector<uint8_t> &value)
    {
        attributes[type].push_back(value);
    }

    std::string toString() const override
    {
        std::ostringstream result;
        for (const auto &attr : attributes)
        {
            result << "Type: " << std::hex << std::setw(4) << std::setfill('0') << attr.first << " Value: ";
            for (const auto &value : attr.second)
            {
                for (const auto &byte : value)
                {
                    result << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
                }
                result << "\n";
            }
        }
        return result.str();
    }
};

class Credential : public AttributeContainer
{
public:
    Credential(const std::string &ssid, const std::string &password, uint16_t authType, uint16_t encType)
    {
        // SSID (0x1045)
        std::vector<uint8_t> ssidValue(ssid.begin(), ssid.end());
        addAttribute(0x1045, ssidValue);

        // MAC Address (0x1020)
        std::vector<uint8_t> macAddress = {0x00, 0x00, 0x00, 0x00, 0x00, 0x02};
        addAttribute(0x1020, macAddress);

        // Network Key (Password) (0x1027)
        std::vector<uint8_t> passwordValue(password.begin(), password.end());
        addAttribute(0x1027, passwordValue);

        // Authentication Type (0x1003)
        std::vector<uint8_t> authTypeValue = {static_cast<uint8_t>(authType >> 8), static_cast<uint8_t>(authType & 0xFF)};
        addAttribute(0x1003, authTypeValue);

        // Encryption Type (0x100F)
        std::vector<uint8_t> encTypeValue = {static_cast<uint8_t>(encType >> 8), static_cast<uint8_t>(encType & 0xFF)};
        addAttribute(0x100F, encTypeValue);

        // Vendor Extension (0x1049)
        std::vector<uint8_t> vendorExtension = {0x00, 0x37, 0x2A, 0x00, 0x01, 0x20};
        addAttribute(0x1049, vendorExtension);
    }

    std::vector<uint8_t> encode() const
    {
        std::vector<uint8_t> payload;
        for (const auto &attr : attributes)
        {
            for (const auto &value : attr.second)
            {
                payload.push_back(static_cast<uint8_t>(attr.first >> 8));
                payload.push_back(static_cast<uint8_t>(attr.first & 0xFF));
                payload.push_back(static_cast<uint8_t>(value.size() >> 8));
                payload.push_back(static_cast<uint8_t>(value.size() & 0xFF));
                payload.insert(payload.end(), value.begin(), value.end());
            }
        }
        return payload;
    }
};

std::vector<uint8_t> convertToWfaWscFormat(const std::string &ssid, const std::string &password, uint16_t authType, uint16_t encType)
{
    Credential credential(ssid, password, authType, encType);
    std::vector<uint8_t> payload = credential.encode();

    // Add the Credential header
    std::vector<uint8_t> wfaWscPayload = {0x10, 0x0E, 0x00, static_cast<uint8_t>(payload.size())};
    wfaWscPayload.insert(wfaWscPayload.end(), payload.begin(), payload.end());

    return wfaWscPayload;
}