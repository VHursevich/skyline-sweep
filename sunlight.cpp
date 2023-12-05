#include "placement.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char **argv) {
  try {
    if (argc != 2)
      throw std::invalid_argument("skyline-sweep WIDTH < section.txt");
    std::istringstream argument(argv[1]);
    long double width;
    std::string extra;
    if (!(argument >> width) || argument >> extra)
      throw std::invalid_argument("expected strip width");
    std::vector<Building> buildings;
    std::vector<sun::Light> schedule;
    std::string line;
    int row = 0;
    while (std::getline(std::cin, line)) {
      ++row;
      std::istringstream parser(line);
      std::string tag;
      if (!(parser >> tag) || tag[0] == '#')
        continue;
      int a, b, c;
      if (!(parser >> a >> b >> c) || parser >> extra)
        throw std::invalid_argument("bad fields on row " + std::to_string(row));
      if (tag == "roof")
        buildings.push_back({a, b, c});
      else if (tag == "west" || tag == "east")
        schedule.push_back({tag == "west", a, b, c});
      else
        throw std::invalid_argument("unknown directive on row " +
                                    std::to_string(row));
    }
    auto roofs = sun::expose(buildings, schedule);
    auto best = sun::best_strip(roofs, width);
    std::cout << "left_m,right_m,height_m,minutes\n" << std::setprecision(14);
    for (auto &roof : roofs)
      for (auto band : roof.bands)
        std::cout << band.left << ',' << band.right << ',' << roof.height << ','
                  << band.minutes << '\n';
    std::cerr << std::setprecision(10) << "strip [" << best.left << ", "
              << best.right << "] at " << best.height << " m   mean "
              << best.meter_minutes / width << " minutes\n";
    return std::cout ? 0 : 1;
  } catch (const std::domain_error &e) {
    std::cerr << e.what() << '\n';
    return 1;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 2;
  }
}
