#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

std::vector<int> readInputFile(const std::string &filename) {
  std::vector<int> values;

  std::ifstream infile(filename);
  int value;

  while (infile >> value) {
    values.push_back(value);
  }
  return values;
}

std::vector<std::pair<int, int>> getSortedIDMap(std::vector<int> ids) {

  std::map<int, int> idMap = std::map<int, int>();

  // gather ID counts
  for (int id : ids) {
    if (idMap.find(id) != idMap.end()) {
      // id exists, increment count
      idMap[id]++;
    } else {
      // id doesn't exist in the map yet, add it and init to 0
      idMap.insert({id, 1});
    }
  }

  // order idMap based on largest value
  std::vector<std::pair<int, int>> idMapVec(idMap.begin(), idMap.end());
  std::sort(idMapVec.begin(), idMapVec.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  return idMapVec;
}

int part1(std::vector<std::pair<int, int>> idMapVec) {
  return idMapVec[0].first * idMapVec[1].first * idMapVec[2].first;
}

int part2(std::vector<std::pair<int, int>> idMapVec) {
  std::reverse(idMapVec.begin(), idMapVec.end());
  return idMapVec[0].first * idMapVec[1].first * idMapVec[2].first;
}

int main(int argc, char *argv[]) {
  std::vector<int> ids = readInputFile(argv[1]);

  std::vector<std::pair<int, int>> idMapVec = getSortedIDMap(ids);
  int p1_answer = part1(idMapVec);
  std::cout << "Part 1: " << p1_answer << std::endl;

  int p2_answer = part2(idMapVec);
  std::cout << "Part 2: " << p2_answer << std::endl;

  return 0;
}
