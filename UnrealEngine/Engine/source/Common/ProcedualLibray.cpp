#include "ProcedualLibray.h"

std::shared_ptr<eng::Mesh> ProcedualLibray::CreateCube()
{
    std::vector<float> vertices = {
          0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
         -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
         -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
          0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,

          0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
         -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
         -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
          0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,

          0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
          0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
          0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
          0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,

         -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
         -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
         -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
         -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,

          0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
         -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
         -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
          0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,

          -0.5f,  0.5f, -0.5f,1.0f, 1.0f, 1.0f, 1.0f, 1.0f ,
           0.5f,  0.5f, -0.5f,1.0f, 1.0f, 1.0f, 0.0f, 1.0f ,
           0.5f, -0.5f, -0.5f,1.0f, 1.0f, 1.0f, 0.0f, 0.0f ,
          -0.5f, -0.5f, -0.5f,1.0f, 1.0f, 1.0f, 1.0f, 0.0f ,
    };


    std::vector<unsigned int> indices = {
        //front
        0,1,2, // 第一个三角形
        0,2,3, // 第二个三角形
        //top
        4,5,6,
        4,6,7,
        //right
        8,9,10,
        8,10,11,
        //left
        12,13,14,
        12,14,15,
        //bottom
        16,17,18,
        16,18,19,
        //back
        20,21,22,
        20,22,23



    };

    eng::VertexLayout layout;
    // Position
    layout.elements.push_back(
        {
            0, // index
            3, // size
            GL_FLOAT, // type
            0  // offset    
        }
    );
    // Color
    layout.elements.push_back(
        {
            1, // index
            3, // size
            GL_FLOAT, // type
            sizeof(float) * 3  // offset    
        }
    );
    // UV
    layout.elements.push_back(
        {
            2, // index
            2, // size
            GL_FLOAT, // type
            sizeof(float) * 6  // offset    
        }
    );

    layout.stride = sizeof(float) * 8;

   return std::make_shared<eng::Mesh>(layout, vertices, indices);
}
