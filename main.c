#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    float x;
    float y;
} Vec;

typedef struct {
    Vec pos;
    Vec vel;
    Vec acc;
    Pixel color;
} Body;

int main() {
    int frame = 0;
    int width = 1280;
    int height = 720;
    int G = 1000000;
    float dt = 0.000003;
    float maxSpeed = 1.0;
    int numberOfBodies = 500;

    Body bodies[numberOfBodies];

    for(int i =0; i<numberOfBodies ; i++){
        bodies[i].pos.x = rand() % width;
        bodies[i].pos.y = rand() % height;
        bodies[i].vel.x = 0;
        bodies[i].vel.y = 0;
        bodies[i].acc.x = 0;
        bodies[i].acc.y = 0;
        bodies[i].color.r = 2*i;
        bodies[i].color.g = i*30;
        bodies[i].color.b = 128;
    }

    while (1){
        frame++;
        char filename[20];
        snprintf(filename, sizeof(filename), "frame_%04d.ppm", frame);
        FILE *file = fopen(filename, "wb");
        fprintf(file, "P6\n");
        fprintf(file, "%d %d\n", width, height);
        fprintf(file, "255\n");
        if (file == NULL) {
            perror("Failed to open file");
            return EXIT_FAILURE;
        }

        for(int i =0; i<numberOfBodies ; i++){
            for(int j=0;j<numberOfBodies;j++){
                if(i!=j){
                    float dx = bodies[j].pos.x - bodies[i].pos.x;
                    float dy = bodies[j].pos.y - bodies[i].pos.y;
                    float dist = sqrt(dx*dx + dy*dy);
                    if(dist<0.01){
                        dist=0.01;
                        bodies[i].vel.x *= -0.5;
                        bodies[i].vel.y *= -0.5;
                    }
                    float force = G / (dist * dist) * dt;
                    bodies[i].acc.x += force * (dx / dist);
                    bodies[i].acc.y += force * (dy / dist);
                }
            }
        }

        for(int i =0; i<numberOfBodies ; i++){
            bodies[i].vel.x += bodies[i].acc.x;
            bodies[i].vel.y += bodies[i].acc.y;
            bodies[i].pos.x += bodies[i].vel.x;
            bodies[i].pos.y += bodies[i].vel.y;
            bodies[i].acc.x = 0;
            bodies[i].acc.y = 0;
            // Limit speed
            float speed = sqrt(bodies[i].vel.x * bodies[i].vel.x + bodies[i].vel.y * bodies[i].vel.y);
            if(speed > maxSpeed){
                bodies[i].vel.x = (bodies[i].vel.x / speed) * maxSpeed;
                bodies[i].vel.y = (bodies[i].vel.y / speed) * maxSpeed;
            }


            // Bounce off walls
            if(bodies[i].pos.x < 0 || bodies[i].pos.x > width){
                bodies[i].vel.x *= -0.8;
                if(bodies[i].pos.x < 0) bodies[i].pos.x = 0;
                if(bodies[i].pos.x > width) bodies[i].pos.x = width;
            }
            if(bodies[i].pos.y < 0 || bodies[i].pos.y > height){
                bodies[i].vel.y *= -0.8;
                if(bodies[i].pos.y < 0) bodies[i].pos.y = 0;
                if(bodies[i].pos.y > height) bodies[i].pos.y = height;
            }
        }


        for(int j = 0 ; j < height ; j++){
            for(int i = 0 ; i < width ; i++){
                Pixel pixel = {0, 0, 0};
                for(int b =0; b<numberOfBodies ; b++){
                    float dx = bodies[b].pos.x - i;
                    float dy = bodies[b].pos.y - j;
                    float distSq = dx*dx + dy*dy;
                    if(distSq<4){
                        pixel = bodies[b].color;
                    }
                }
                fwrite(&pixel, sizeof(Pixel), 1, file);
            }
        }
        printf("Frame %d: Body 0 Position=(%.2f, %.2f) Velocity=(%.2f, %.2f)\n", frame,bodies[0].pos.x, bodies[0].pos.y,bodies[0].vel.x,bodies[0].vel.y);

        fclose(file);

        if(frame%100==0){
            printf("Writing %s...\n", filename);
        }
        if(frame>=100000) break;
    }
    printf("Creating video from frames...\n");
    system("ffmpeg -i frame_%04d.ppm video.mp4 -y");
    printf("Video video.mp4 created from frames.\n");
    system("sleep 2");
    printf("Cleaning up frame files...\n");
    system("rm frame_*.ppm");
    printf("Frame files cleaned up.\n");
    return 0;
}
