#include "loadobj.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>

bool loadOBJ(
    const std::string& path,
    std::vector<glm::vec3>& out_vertices,
    std::vector<glm::vec2>& out_uvs,
    std::vector<glm::vec3>& out_normals
    ) {
    std::vector<glm::vec3> temp_vertices;
    std::vector<glm::vec2> temp_uvs;
    std::vector<glm::vec3> temp_normals;

    struct VertexIndex {
        unsigned int v, vt, vn;
    };

    std::vector<VertexIndex> polygon;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Impossible d'ouvrir : " << path << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "v") {
            glm::vec3 v; ss >> v.x >> v.y >> v.z;
            temp_vertices.push_back(v);
        }
        else if (prefix == "vt") {
            glm::vec2 uv; ss >> uv.x >> uv.y;
            temp_uvs.push_back(uv);
        }
        else if (prefix == "vn") {
            glm::vec3 n; ss >> n.x >> n.y >> n.z;
            temp_normals.push_back(n);
        }
        else if (prefix == "f") {
            polygon.clear();

            std::string vtx;
            while (ss >> vtx) {
                VertexIndex idx = {0,0,0};

                if (sscanf(vtx.c_str(), "%u/%u/%u", &idx.v, &idx.vt, &idx.vn) == 3) {
                    // v/vt/vn
                }
                else if (sscanf(vtx.c_str(), "%u//%u", &idx.v, &idx.vn) == 2) {
                    // v//vn
                }
                else if (sscanf(vtx.c_str(), "%u/%u", &idx.v, &idx.vt) == 2) {
                    // v/vt
                }
                else if (sscanf(vtx.c_str(), "%u", &idx.v) == 1) {
                    // v
                }

                polygon.push_back(idx);
            }

            // TRIANGULATION AUTOMATIQUE (triangle fan)
            for (int i = 1; i + 1 < (int)polygon.size(); i++) {
                VertexIndex tri[3] = {
                    polygon[0],
                    polygon[i],
                    polygon[i+1]
                };

                for (int k = 0; k < 3; k++) {
                    unsigned int vi = tri[k].v;
                    out_vertices.push_back(temp_vertices[vi - 1]);

                    if (tri[k].vt > 0 && tri[k].vt <= temp_uvs.size())
                        out_uvs.push_back(temp_uvs[tri[k].vt - 1]);
                    else
                        out_uvs.push_back(glm::vec2(0,0));

                    if (tri[k].vn > 0 && tri[k].vn <= temp_normals.size())
                        out_normals.push_back(temp_normals[tri[k].vn - 1]);
                    else
                        out_normals.push_back(glm::vec3(0,0,1));
                }
            }
        }
    }

    //std::cout << "OBJ chargé : " << out_vertices.size() << " vertices" << std::endl;
    return true;
}
