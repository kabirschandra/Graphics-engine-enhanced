#include "../include/sdl_backend/sdl_backend.h++"
#include "../include/framebuffer/framebuffer.h++"
#include "../include/framebuffer/additional.h++"
#include "../include/3d/point3d.h++"
#include "../include/3d/face3d.h++"
#include "../include/obj/obj.h++"
#include "../include/3d/depth_buffer.h++"
#include "../include/3d/painters_algorithm.h++"
#include "../include/3d/transforms.h++"
#include "../include/3d/shading.h++"
#include "../include/3d/additional.h++"

int main(void) {

    Framebuffer frameBuffer(1280, 720, 300.0f);
    SDLBackend backend;

    if(!backend.init(frameBuffer.get_width(), frameBuffer.get_height(), 1, 30.0f)) {
        return 1;
    }

    //Preprocessing
    DepthBuffer d(frameBuffer);
   
    /*
    Point3D p1(-150, -100, 0);
    Point3D p2(150, -100, 0);
    Point3D p3(0, 200, 0);
    Face3D f(p1, p2, p3);
    OBJ obj("./obj/diablo3_pose.obj");

    float angle = 0;
    Colour c = COLOUR_PRESET::WHITE;
    */

    while(backend.begin_frame()) {


        frameBuffer.clear(COLOUR_PRESET::BLACK);
        d.clear();
        //Start framebuffer update here

        /*
        //OBJECT TRANSFORM, CAMERA TRANSFORM, PERSPECTIVE TRANSFORM
        float radius = 3;
        Point3D eye(
            radius * std::sin(angle),
            0, 
            radius * std::cos(angle)
        );
        Point3D centre(0, 0, 0);
        Point3D up(0, 1, 0);
        Camera camera = {eye, centre, up};
        auto fobj = obj.get_faces();
        auto fNorm = d3_additional::generate_normals(obj.get_faces(), frameBuffer, 60);

        for(auto &face : fobj) {

            //face = transforms::homogenous_rotate(face, 0, angle, 0); 
            face = transforms::camera_transform(face, camera);

            Colour cT = shading::shade_triangle_phong(face, c, {2, 3, 5}, camera);
            Face3D fr = transforms::homogenous_project_perspective(face, frameBuffer.get_width(), frameBuffer.get_height(), frameBuffer.get_scale(), 3.0f);

            d.render({fr}, cT, true);
        }


        angle+=0.01;
        
        frameBuffer.draw_wireframe(fobj, COLOUR_PRESET::BLUE, 3.0f, true);
        */

        Point3D p = {-0.5f, -0.3333f ,0};
        Point3D pE = {0.5, 0.3333, 100};

        Line3D l = {p, pE};

        Camera c = {
            {0, 0, 1},
            {0, 0, 0},
            {0, 1, 0}
        };

        Line3D pProj = transforms::camera_transform(l, c);
        pProj = transforms::homogenous_project_perspective(pProj, frameBuffer.get_width(), frameBuffer.get_height(), frameBuffer.get_scale(), 3.0f);
        d.render(pProj, COLOUR_PRESET::RED, 10);

        Point3D point = transforms::camera_transform(pE, c);
        point = transforms::homogenous_project_perspective(point, frameBuffer.get_width(), frameBuffer.get_height(), frameBuffer.get_scale(), 3.0f);
        d.render(point, COLOUR_PRESET::BLUE, 10);


        //End
        backend.end_frame(frameBuffer.get_data());
    }

    return 0;
}













