#include "save/SaveSystem.hpp"
#include "save/SaveError.hpp"
#include "utils/DataPath.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace {
	const std::string kSaveDirectory = "saves";
	const std::string kChecksumWord = "checksum ";
	constexpr unsigned long long kHashBase = 31;
	constexpr unsigned long long kHashModulo = 1000000007;

	void checkSlot(int slot) {
		if (slot < 1 || slot > SaveSystem::kSlotsCount) {
			throw SaveError("неверный номер слота " + std::to_string(slot));
		}
	}
}

void SaveSystem::save(const GameState& state, int slot) const {
	checkSlot(slot);
	std::filesystem::create_directories(dataPath(kSaveDirectory));

	std::string text = writer_.write(state);
	std::ofstream file(getSlotPath(slot));
	if (!file) {
		throw SaveError("не удалось открыть файл " + getSlotPath(slot) + " для записи");
	}
	file << text << kChecksumWord << computeChecksum(text) << "\n";
	if (!file) {
		throw SaveError("ошибка при записи файла " + getSlotPath(slot));
	}
}

GameState SaveSystem::load(int slot) const {
	checkSlot(slot);
	std::ifstream file(getSlotPath(slot));
	if (!file) {
		throw SaveError("файл " + getSlotPath(slot) + " не найден");
	}
	std::ostringstream content;
	content << file.rdbuf();
	std::string text = content.str();

	size_t checksumPosition = text.rfind(kChecksumWord);
	if (checksumPosition == std::string::npos) {
		throw SaveError("в файле нет контрольной суммы");
	}
	std::string body = text.substr(0, checksumPosition);
	std::istringstream checksumLine(text.substr(checksumPosition + kChecksumWord.size()));
	std::string savedChecksum;
	checksumLine >> savedChecksum;
	if (savedChecksum != computeChecksum(body)) {
		throw SaveError("контрольная сумма не совпадает, файл повреждён или изменён вручную");
	}

	try {
		return reader_.read(body);
	}
	catch (const SaveError&) {
		throw;
	}
	catch (const std::exception& error) {
		throw SaveError(std::string("некорректные данные: ") + error.what());
	}
}

SlotInfo SaveSystem::getSlotInfo(int slot) const {
	SlotInfo info;
	std::ifstream file(getSlotPath(slot));
	if (!file) {
		return info;
	}

	info.exists = true;
	std::string header;
	int version = 0;
	std::string modeWord;
	std::string levelWord;
	file >> header >> version >> modeWord >> info.modeName >> levelWord >> info.levelNumber;
	info.isReadable = !file.fail() && modeWord == "mode" && levelWord == "level";
	return info;
}

std::string SaveSystem::getSlotPath(int slot) {
	return dataPath(kSaveDirectory + "/slot" + std::to_string(slot) + ".txt");
}

std::string SaveSystem::computeChecksum(const std::string& text) {
	unsigned long long hash = 0;
	for (char symbol : text) {
		hash = (hash * kHashBase + static_cast<unsigned char>(symbol)) % kHashModulo;
	}
	return std::to_string(hash);
}
