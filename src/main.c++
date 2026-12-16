#include "../include/sdl_backend/sdl_backend.h++"
#include "../include/framebuffer/framebuffer.h++"
#include "../include/3d/point3d.h++"
#include "../include/3d/face3d.h++"
#include "../include/obj/obj.h++"

int main(void) {

    Framebuffer frameBuffer(1280, 720, 500.0f);
    SDLBackend backend;

    if(!backend.init(frameBuffer.get_width(), frameBuffer.get_height(), 1, 10.0f)) {
        return 1;
    }

    //Preprocessing

    /*
    Point3D p1(0, 0, 100);
    Point3D p2(50, 50, 50);
    Point3D p3(100, 299, 100);
    Face3D f(p1, p2, p3);
    */
    //OBJ obj("./obj/Wolf_obj.obj");
    ScreenPoint p1(95, 38);
    ScreenPoint p2(50, 50);
    ScreenPoint p3(100, 299);

    while(backend.begin_frame()) {
        frameBuffer.clear(COLOUR_PRESET::BLACK);
        //Start framebuffer update here

        //ScreenFace f2 = f.project_orthogonal(frameBuffer);
        //frameBuffer.draw_face(f2, COLOUR_PRESET::WHITE);
        frameBuffer.fill_triangle_scanline(ScreenFace(p1, p2, p3), COLOUR_PRESET::BLUE);
        p1.x++;
        p2.y++;
        /*
        for(Face3D f : obj.get_faces()) {
            ScreenFace f2 = f.project_orthogonal(frameBuffer);
            frameBuffer.draw_face(f2, COLOUR_PRESET::WHITE);
        }
        */


        //End
        backend.end_frame(frameBuffer.get_data());
    }

    return 0;
}













