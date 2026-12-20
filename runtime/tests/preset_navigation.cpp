// SPDX-License-Identifier: AGPL-3.0-only
#include "rhythmer/plugin/preset_rows.h"
#include "rhythmer/shell/preset_index.h"
#include <cassert>
#include <iostream>
using namespace rhythmer;
int main() {
    unsigned checked = 0;
    auto verify = [&](const PluginProgramList& list) {
        assert(preset_index(-1,list.size()) == (list.empty()?0:list.size()-1));
        assert(preset_index(list.size(),list.size()) == 0);
        for (const auto& p : list) {
            auto place = preset_place(list,p.index);
            auto rows = preset_rows(list,place.folder,p.index);
            assert(place.row < rows.size() && !rows[place.row].folder);
            assert(list[rows[place.row].at].index == p.index);
            assert(program_keyed(list,program_key(p))==p.index);
            while (!place.folder.empty()) {
                auto parent = preset_folder_up(place.folder);
                auto above = preset_rows(list,parent,p.index);
                auto at = preset_row_of_folder(list,place.folder,p.index);
                assert(at < above.size() && above[at].folder && above[at].current);
                assert(above[at].name == preset_folder_name(place.folder));
                place.folder = parent;
            }
            ++checked;
        }
    };
    verify({});
    verify(PluginProgramList({{99,"Bass","One/Sub"},{4,"Bass","Two/Sub"},{18,"Keys",""}}));
    std::string line;
    std::vector<PluginProgram> items;
    unsigned banks = 0;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            assert(!items.empty());
            verify(PluginProgramList(std::move(items)));
            items.clear();
            ++banks;
        } else items.push_back({int(items.size()),line,{}});
    }
    assert(items.empty() && banks);
    std::cout << "Preset bank lists " << banks << ", names " << checked-3 << ", nested fixtures 3\n";
}
