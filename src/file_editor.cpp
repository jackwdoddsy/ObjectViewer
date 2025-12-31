#include <iostream>
#include <sstream>
#include <fstream>
#include <regex>

using namespace std;

int main()
{
    ifstream readfile("penger.txt");
    ofstream writefile("meshdata.h");
    writefile << "#pragma once\n\n";
    writefile << "typedef struct {double x, y, z;} vec3d;\n\n";
    writefile << "// vertices \nvec3d vs[326] = {\n";
    string line;
    regex vertex_regex(R"(\{x:\s*([-.\d]+),\s*y:\s*([-.\d]+),\s*z:\s*([-.\d]+)\})");
    smatch match;

    while(getline(readfile, line)){
        if(regex_search(line, match, vertex_regex)){
            writefile << "    { " << match[1] << ", " << match[2] << ", " << match[3] << "},\n";
        }
    }

    writefile << "};\n\n// Faces\nint fs[626][3] = {\n";

    // Reset file to beginning to read faces
    readfile.clear();
    readfile.seekg(0, ios::beg);

    regex face_regex(R"(\[([\d\s,]+)\])");
    while (getline(readfile, line)) {
        if (regex_search(line, match, face_regex)) {
            string numbers = match[1];
            // Remove extra spaces
            numbers = regex_replace(numbers, regex(R"(\s+)"), " ");
            writefile << "    { " << numbers << "},\n";
        }
    }

    writefile << "};\n";

    readfile.close();
    writefile.close();
    return 0;
}
