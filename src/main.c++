#include "../include/sdl_backend/sdl_backend.h++"
#include "../include/framebuffer/framebuffer.h++"

int main(void) {

    Framebuffer frameBuffer(300, 300);
    SDLBackend backend;

    if(!backend.init(frameBuffer.get_width(), frameBuffer.get_height(), 4, 10.0f)) {
        return 1;
    }

    //Preprocessing
    std::vector<Face> faces = OBJ::load("../obj/diablo3_pose.obj");


    while(backend.begin_frame()) {
        //Start framebuffer update here




        //End
        backend.end_frame(frameBuffer.get_data());
    }

    return 0;
}













