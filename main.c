#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

// Add colors to luminance through ANSI escape codes.

#define PI 3.14159265

const char *luminance_chars = ".,-~:;=!*#$@";

const int screen_width = 40;
const int screen_height = 40;

const float theta_spacing = 0.07;
const float phi_spacing = 0.02;

const float R1 = 1;
const float R2 = 2;
const float K2 = 5;

const float K1 = screen_width*K2*3/(8*(R1+R2));

/*
To project a point that is part of a 3D object, with (x, y, z) components, onto a 2D screen.

Assume the screen is located z' units away from the viewer. The corresponding 2D position on the screen is x', y'.
Through similar right triangles, the relative proportions are maintained: y'/z' = y/z, and y' = (yz')/z.
Since z' is a fixed constant, and not functionally a coordinate, it can be renamed to K1.
(x', y') = (K1x/z, K1y/z).

A z-buffer is a list which stores the z coordinate of everything that is drawn. If a location needs to be plotted,
the z-buffer is first checked to see if we're plotting in front of what's there already.

*/ 

void render_frame(float A, float B) {
  // Precompute sines and cosines of A and B.
  float cosA = cos(A);
  float cosB = cos(B);
  float sinA = sin(A);
  float sinB = sin(B);

  char output[screen_width][screen_height];
  memset(output, ' ', screen_width * screen_height);

  float z_buffer[screen_width][screen_height];
  memset(z_buffer, 0, screen_width * screen_height * sizeof(float));

  // Theta goes around the cross-sectional circle of a torus.
  for (float theta = 0; theta < 2*PI; theta += theta_spacing) {
    // Precompute sines and cosines of theta.
    float sinTheta = sin(theta);
    float cosTheta = cos(theta);

    // Phi goes around the center of revolution of a torus.
    for (float phi = 0; phi < 2*PI; phi += phi_spacing) {
      // Precomute sines and cosines of phi.
      float sinPhi = sin(phi);
      float cosPhi = cos(phi);

      // The (x, y) coordinate of the circle, before revolving.
      float circleX = R2 + R1 * cosTheta;
      float circleY = R1 * sinTheta;

      // Final 3D (x, y, z) coordinates after rotations, directly from the math above.
      float x = circleX*(cosB*cosPhi + sinA*sinB*sinPhi)
        - circleY*cosA*sinB;
      float y = circleX*(sinB*cosPhi - sinA*cosB*sinPhi)
        + circleY*cosA*cosB;
      float z = K2 + cosA*circleX*sinPhi + circleY*sinA;

      float ooz = 1/z; // One over 'z'.

      // 2D (x, y) screen coordinates projection. Note that y is negated, as y goes up in 3D space, but down on 2D displays.
      int xp = (int)(screen_width / 2 + K1*ooz*x);
      int yp = (int)(screen_height / 2 - K1*ooz*y);

      // Calculate luminance.
      float L = cosPhi * cosTheta * sinB - cosA * cosTheta * sinPhi -
        sinA * sinTheta + cosB * (cosA * sinTheta - cosTheta * sinA * sinPhi);
      // L ranges from -sqrt(2) to +sqrt(2). If it's < 0, the surface is pointing
      // away from us, so we won't plot it.
      if (L > 0) {
        // Test against the z-buffer. Larger 1/z means the pixel is closer to the viewer than what's already plotted.
        if (ooz > z_buffer[xp][yp]) {
          z_buffer[xp][yp] = ooz;
          int luminance_index = L * 8;
          // Luminance index is in the range 0..11 (8 * sqrt(2) = 11.3)
          output[xp][yp] = luminance_chars[luminance_index];
        }
      }
    }
  }

  printf("\x1b[H");
  for (int j = 0; j < screen_height; j++) {
    for (int i = 0; i < screen_width; i++) {
      putchar(output[i][j]);
    }
    putchar('\n');
  }
}

int main(void) {
  // These variables describe rotations around the axes of the torus.
  float A = 0;
  float B = 0;
  while (true) {
    A += 0.07;
    B += 0.03;
    render_frame(A, B);
    usleep(30000);
  }
  return 0;
}
