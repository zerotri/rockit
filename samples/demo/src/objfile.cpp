#include "objfile.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <rockit/math/vec3.h>


int LoadObjFile(const char* filename, Vec3Array& vertices)
{
    Vec3Array inputVertices;
    Vec2Array inputUvs;
    Vec3Array inputNormals;

    int numTriangles = 0;

    FILE * file = fopen(filename, "r");
    if( file == nullptr ){
        printf("Failed to open file %s\n", filename);
        return -1;
    }

    while( true ) {
        char lineHeader[128];
        // read the first word of the line
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF)
            break; // EOF = End Of File. Quit the loop.

        if ( strcmp( lineHeader, "v" ) == 0 ) {
            Rockit::Vec3 vertex = {0};
            fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
            inputVertices.Add(vertex);
        }
        else if ( strcmp( lineHeader, "vt" ) == 0 ){
            Rockit::Vec2 uv = {0};
            fscanf(file, "%f %f\n", &uv.x, &uv.y );
            inputUvs.Add(uv);
        }else if ( strcmp( lineHeader, "vn" ) == 0 ){
            Rockit::Vec3 normal;
            fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z );
            inputNormals.Add(normal);
        }else if ( strcmp( lineHeader, "f" ) == 0 ) {
            unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
            int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2] );
            if (matches != 9){
                printf("File can't be read by our simple parser : ( Try exporting with other options\n");
                return -1;
            }
            vertices.Add(inputVertices[vertexIndex[0]]);
            vertices.Add(inputVertices[vertexIndex[1]]);
            vertices.Add(inputVertices[vertexIndex[2]]);
            numTriangles++;
//            uvIndices    .push_back(uvIndex[0]);
//            uvIndices    .push_back(uvIndex[1]);
//            uvIndices    .push_back(uvIndex[2]);
//            normalIndices.push_back(normalIndex[0]);
//            normalIndices.push_back(normalIndex[1]);
//            normalIndices.push_back(normalIndex[2]);
        }
    }
    return numTriangles;
}