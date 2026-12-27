#include "saveMap.h"
#include <asserts.h>
#include <entityIdHolder.h>
#include <player.h>
#include <entities/slime.h>
#include <entities/droppedItem.h>


struct BlockSaveRepresentation1
{
	std::uint16_t type = 0;

	Block toBlock()
	{
		Block b;
		b.type = type;
		return b;
	}
};

struct TreeSaveRepresentation1
{
	std::uint8_t treeCol = 0;
	std::uint8_t treeRow = 0;

	Tree toTree()
	{
		Tree t;
		t.treeCol = treeCol;
		t.treeRow = treeRow;
		return t;
	}
};

const int VERSION = 1;

BlockSaveRepresentation1 toBlockRepresentation(Block b)
{
	BlockSaveRepresentation1 rez;
	rez.type = b.type;
	return rez;
}

TreeSaveRepresentation1 toTreeRepresentation(const Tree& t)
{
	TreeSaveRepresentation1 rez;
	rez.treeCol = t.treeCol;
	rez.treeRow = t.treeRow;
	return rez;
}

bool saveBlockDataToFile(std::vector<Block> blocks, int w, int h, const char* fileName)
{

	std::ofstream f(fileName, std::ios::binary);

	if (!f.is_open()) { return false; }

	permaAssertDevelopement(blocks.size() == w * h);
	permaAssertDevelopement(blocks.size() != 0);
	if (blocks.size() != w * h) { return false; }
	if (blocks.size() == 0) { return false; }

	f.write((const char*)&VERSION, sizeof(VERSION));
	f.write((const char*)&w, sizeof(w));
	f.write((const char*)&h, sizeof(h));

	for (const Block& block : blocks)
	{
		BlockSaveRepresentation1 rep = toBlockRepresentation(block);
		f.write(reinterpret_cast<const char*>(&rep), sizeof(rep));
	}

	f.close();

	return true;

}

bool saveTreeDataToFile(std::vector<Tree> trees, int w, int h, const char* fileName)
{
	std::ofstream f(fileName, std::ios::binary);

	if (!f.is_open()) { return false; }

	permaAssertDevelopement(trees.size() == w * h);
	permaAssertDevelopement(trees.size() != 0);
	if (trees.size() != w * h) { return false; }
	if (trees.size() == 0) { return false; }

	f.write((const char*)&VERSION, sizeof(VERSION));
	f.write((const char*)&w, sizeof(w));
	f.write((const char*)&h, sizeof(h));

	for (const Tree& tree : trees)
	{
		TreeSaveRepresentation1 rep = toTreeRepresentation(tree);
		f.write(reinterpret_cast<const char*>(&rep), sizeof(rep));
	}


	f.close();

	return true;

}

bool loadBlockDataFromFile(std::vector<Block>& blocks, int& w, int& h, const char* fileName)
{

	blocks.clear();
	w = 0;
	h = 0;

	std::ifstream f(fileName, std::ios::binary);

	if (!f.is_open()) { return false; }

	//read dimensions
	int readVersion = 0;

	f.read((char*)&readVersion, sizeof(readVersion));
	f.read((char*)&w, sizeof(w));
	f.read((char*)&h, sizeof(h));

	if (!f || w <= 0 || h <= 0)
	{
		f.close();
		return false;

	}

	if (w > 10000) { f.close(); return false; } //probably corrupt data
	if (h > 10000) { f.close(); return false; } //probably corrupt data

	//read block data

	switch (readVersion)
	{
		case 1:
		{
			size_t blockCount = w * h;
			blocks.resize(blockCount);

			for (int i = 0; i < blockCount; i++)
			{
			BlockSaveRepresentation1 read;
			f.read((char*)&read, sizeof(read));
			if (!f)
			{
				blocks.clear();
				w = 0;
				h = 0;
				f.close();
				return false;
			}
			blocks[i] = read.toBlock();
		}
		break;
	}

	default:
	{
		//incorrect version
		w = 0;
		h = 0;
		f.close();
		return false;

	}
	}



	for (int i = 0; i < blocks.size(); i++)
	{
		blocks[i].sanitize();
	}

	f.close();
	return true;

}

bool loadTreeDataFromFile(std::vector<Tree>& trees, int& w, int& h, const char* fileName)
{
	trees.clear();
	w = 0;
	h = 0;

	std::ifstream f(fileName, std::ios::binary);
	if (!f.is_open()) { return false; }

	int readVersion = 0;
	f.read(reinterpret_cast<char*>(&readVersion), sizeof(readVersion));
	f.read(reinterpret_cast<char*>(&w), sizeof(w));
	f.read(reinterpret_cast<char*> (&h), sizeof(h));

	if (!f || w <= 0 || h <= 0 || w > 10000 || h > 10000)
	{
		trees.clear();
		w = 0;
		h = 0;
		return false;
	}
	switch (readVersion)
	{
	case 1:
	{
		const size_t treeCount = static_cast<size_t>(w) * static_cast<size_t>(h);
		trees.resize(treeCount);

		for (size_t i = 0; i < treeCount; ++i)
		{
			TreeSaveRepresentation1 read;
			f.read(reinterpret_cast<char*>(&read), sizeof(read));
			if (!f)
			{
				trees.clear();
				w = 0;
				h = 0;
				return false;
			}
			trees[i] = read.toTree();
		}
		break;
	}
	default:
	{
		trees.clear();
		w = 0;
		h = 0;
		return false;
	}
	}

	// Remove this loop if Tree doesn't have sanitize():
	for (Tree& tree : trees)
	{
		tree.sanitize();
	}

	return true;

}

using Json = nlohmann::json;
void saveWorld(WorldMaps& maps, EntityHolder& entities, Player& player)
{
	std::error_code errorCode;
	std::filesystem::create_directory(RESOURCES_PATH"../saves/", errorCode);

	saveBlockDataToFile(maps.foregroundMap.mapData, maps.foregroundMap.w, maps.foregroundMap.h, RESOURCES_PATH "../saves/foreground.bin.tmp");
	saveBlockDataToFile(maps.backgroundMap.mapData, maps.backgroundMap.w, maps.backgroundMap.h, RESOURCES_PATH "../saves/background.bin.tmp");
	saveTreeDataToFile(maps.treeMap.mapData, maps.treeMap.w, maps.treeMap.h, RESOURCES_PATH "../saves/trees.bin.tmp");

	//id holder
	{
		std::ofstream f(RESOURCES_PATH "../saves/idHolder.txt.tmp");
		f << entities.idHolder.idCounter;
		f.close();
	}

	//player
	{
		Json j = player.formatToJson();
		std::ofstream f(RESOURCES_PATH "../saves/player.txt.tmp");
		f << j.dump(2);
		f.close();
	}

	//entities
	{
		Json j;
		for (auto& e : entities.entities)
		{
			j[std::to_string(e.first)] = e.second->formatToJson();
		}

		std::ofstream f(RESOURCES_PATH "../saves/entities.txt.tmp");
		f << j.dump(2);
		f.close();
	}

	//rename temp files 
	std::filesystem::rename(RESOURCES_PATH "../saves/foreground.bin.tmp", RESOURCES_PATH "../saves/foreground.bin", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/background.bin.tmp", RESOURCES_PATH "../saves/background.bin", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/trees.bin.tmp", RESOURCES_PATH "../saves/trees.bin", errorCode);
	
	std::filesystem::rename(RESOURCES_PATH "../saves/idHolder.txt.tmp", RESOURCES_PATH "../saves/idHolder.txt", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/player.txt.tmp", RESOURCES_PATH "../saves/player.txt", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/entities.txt.tmp", RESOURCES_PATH "../saves/entities.txt", errorCode);


}

bool loadWorld(WorldMaps & maps, EntityHolder & entities, Player & player)
{
	//gameData = {};
	entities.entities.clear();
	player = {};
	entities.idHolder = {};

	if (!loadBlockDataFromFile(maps.foregroundMap.mapData, maps.foregroundMap.w, maps.foregroundMap.h, RESOURCES_PATH "../saves/foreground.bin"))
	{
		return false;
	}
	if (!loadBlockDataFromFile(maps.backgroundMap.mapData, maps.backgroundMap.w, maps.backgroundMap.h, RESOURCES_PATH "../saves/background.bin"))
	{
		return false;
	}
	if (!loadTreeDataFromFile(maps.treeMap.mapData, maps.treeMap.w, maps.treeMap.h, RESOURCES_PATH "../saves/trees.bin"))
	{
		return false;
	}

	//id holder
	{
		std::ifstream f(RESOURCES_PATH "../saves/idHolder.txt");
		if (!f.is_open()) { return false; }
		f >> entities.idHolder.idCounter;
		f.close();
	}

	//player
	{
		std::ifstream f(RESOURCES_PATH "../saves/player.txt");
		if (!f.is_open()) return false;

		Json j;
		j = Json::parse(f, nullptr, /*allow exceptions*/false);
		if (!player.loadFromJson(j)) { return false; }
	}
	//entities
	{
		std::ifstream f(RESOURCES_PATH "../saves/entities.txt");
		if (!f.is_open())return false;


		Json j;
		j = Json::parse(f, nullptr, /*allow exceptions*/false);

		for (auto& it = j.begin(); it != j.end(); ++it)
		{
			const std::string& keyStr = it.key();
			bool isNumeric = !keyStr.empty() && std::all_of(keyStr.begin(), keyStr.end(), ::isdigit);

			if (!isNumeric) continue; //skip non-numeric

			std::uint64_t id = 0;

			for (auto c : keyStr)
			{
				id *= 10;
				id += c - '0';
			}

			Json& entityJson = it.value();
			int entityType = 0;

			if (entityJson["entityType"].is_number())
			{
				entityType = entityJson["entityType"];

				switch (entityType)
				{
				case EntityType_Slime:
				{
					Slime slime;
					if (slime.loadFromJson(entityJson))
					{
						entities.entities[id] = std::make_unique<Slime>(slime);
					}
					break;
				}

				case EntityType_DroppedItem:
				{

					DroppedItem item;
					if (item.loadFromJson(entityJson))
					{
						entities.entities[id] = std::make_unique<DroppedItem>(item);
					}
					break;
				}

				}
			}
		}
	
	}


	return true;
}

void saveWorldOnly(WorldMaps& maps)
{
	std::error_code errorCode;
	std::filesystem::create_directory(RESOURCES_PATH"../saves/", errorCode);

	saveBlockDataToFile(maps.foregroundMap.mapData, maps.foregroundMap.w, maps.foregroundMap.h, RESOURCES_PATH "../saves/foreground.bin.tmp");
	saveBlockDataToFile(maps.backgroundMap.mapData, maps.backgroundMap.w, maps.backgroundMap.h, RESOURCES_PATH "../saves/background.bin.tmp");
	saveTreeDataToFile(maps.treeMap.mapData, maps.treeMap.w, maps.treeMap.h, RESOURCES_PATH "../saves/trees.bin.tmp");

	//rename temp files 
	std::filesystem::rename(RESOURCES_PATH "../saves/foreground.bin.tmp", RESOURCES_PATH "../saves/foreground.bin", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/background.bin.tmp", RESOURCES_PATH "../saves/background.bin", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/trees.bin.tmp", RESOURCES_PATH "../saves/trees.bin", errorCode);

}

void saveEntitiesOnly(EntityHolder& entities, Player & player)
{
	std::error_code errorCode;
	std::filesystem::create_directory(RESOURCES_PATH"../saves/", errorCode);

	//player
	{
		Json j = player.formatToJson();
		std::ofstream f(RESOURCES_PATH "../saves/player.txt.tmp");
		f << j.dump(2);
		f.close();
	}

	//entities
	{
		Json j;
		for (auto& e : entities.entities)
		{
			j[std::to_string(e.first)] = e.second->formatToJson();
		}

		std::ofstream f(RESOURCES_PATH "../saves/entities.txt.tmp");
		f << j.dump(2);
		f.close();
	}

	//rename temp files
	std::filesystem::rename(RESOURCES_PATH "../saves/idHolder.txt.tmp", RESOURCES_PATH "../saves/idHolder.txt", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/player.txt.tmp", RESOURCES_PATH "../saves/player.txt", errorCode);
	std::filesystem::rename(RESOURCES_PATH "../saves/entities.txt.tmp", RESOURCES_PATH "../saves/entities.txt", errorCode);

}
