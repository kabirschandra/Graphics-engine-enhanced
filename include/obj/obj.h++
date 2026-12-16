#pragma once
#include "../sdl_backend/sdl_backend.h++"
#include "../framebuffer/framebuffer.h++"
#include "../3d/point3d.h++"
#include "../3d/face3d.h++"
#include <vector>
#include <fstream>
#include <string>
#include <regex>
#include <stdexcept>
#include <sstream>

class OBJ {
    private:
    std::vector<Face3D> faces;

    public:
    OBJ() {}
    OBJ(const std::string &fileName) {
        if(read_file(fileName) != 0) {
            throw std::runtime_error("Failed to load: " + fileName + "\n");
        }
    }


    int read_file(const std::string &fileName) {
        faces.clear();
        std::ifstream file(fileName);

        if(!file) {
            std::cerr << "Could not open: " << fileName;
            return 1;
        }

        std::string line;
        std::vector<Point3D> verticies = {};
        while(std::getline(file, line)) {

            std::istringstream stream(line);
            std::string type;

            stream >> type;

            if(type == "v") {
                float x, y, z;
                if(stream >> x >> y >> z) {
                    Point3D p(x, y, z);
                    verticies.push_back(p);

                } else {
                    std::cerr << "Failed to record verticies in: " << fileName << ", line: " << line << "\n";
                    return 2;
                }

            } else if(type == "f") {

                std::string v;
                std::vector<int> faceIdx = {};

                int loops = 0;
                while(stream >> v) {

                    try {
                        int i = std::stoi(v) - 1;
                        faceIdx.push_back(i);

                    } catch(const std::invalid_argument &e) {
                        std::cerr << "Malformed face: " << fileName << ", line: " << line << "\n";
                        return 2;

                    } catch(const std::out_of_range &e) {
                        std::cerr << "Invalid face index in: " << fileName << ", line: " << line << "\n";
                        return  2;
                    }


                    loops++;
                }

                if(loops < 3) {
                    std::cerr << "Inapropriate polygon: " << fileName << ", line: " << line << "\n";
                    return 2;

                } else {
                    //Triangulate
                    for(int i = 1; i + 1 < faceIdx.size(); i++) {
                        this->faces.push_back(Face3D(
                            verticies[faceIdx[0]],
                            verticies[faceIdx[i]],
                            verticies[faceIdx[i + 1]]
                        ));
                    }
                
                }


            } else {
                continue;
            }

            //..Other logic
        }
        return 0;
    }

    const std::vector<Face3D> &get_faces(void) const {
        return this->faces;
    }
};







