#ifndef WIFIPAYLOADCONVERTER_H
#define WIFIPAYLOADCONVERTER_H

#include <vector>
#include <string>

std::vector<uint8_t> convertToWfaWscFormat(const std::string &ssid, const std::string &password, uint16_t authType, uint16_t encType);

#endif // WIFIPAYLOADCONVERTER_H