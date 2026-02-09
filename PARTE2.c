#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double theta(double d, double r1, double r2);
double vel2(double v, double th, double m1, double m2);
double vel1(double v, double v2, double m1, double m2);
double phi(double v, double v2, double th, double m1, double m2);
double xf_m(double xi, double vxi, double dt);
double colision(double x1, double x2, double y1, double y2);

// Parámetros
double theta(double d, double r1, double r2)
 {
    return(asin(d/(r1 + r2)));
 }

double vel2(double v, double th, double m1, double m2)
 {
   double M = m2/m1;
    return((2*v*cos(th))/(1 + M));
 }

double vel1(double v, double v2, double m1, double m2)
 {
   double M = m2/m1;
    return(sqrt(v*v - v2*v2*M));
 }

double phi(double v, double v2, double th, double m1, double m2)
 {
   double M = m2/m1;
    return(asin(((v*sin(th)*cos(th)*2)/((1.0 + M)*sqrt((v*v - v2*v2*M))))));
 }

double xf_m(double xi, double vxi, double dt)
 {
   return(xi + vxi*dt);
 }

double colision(double x1, double x2, double y1, double y2)
 {
   return(sqrt(((x2-x1)*(x2-x1))+((y2-y1)*(y2-y1))));
 }

int main()
 {
    double v = 3.0;
    double d = 0.5;

    double r1 = 5.0;
    double r2 = 3.0;
    double m1 = 20.0;
    double m2 = 3.0;

    double dt = 0.1;
    
    FILE *pfile = fopen("C:\\Users\\52487\\Desktop\\BILLAR\\Choque_masas.csv", "wt");

      double th = theta(d, r1, r2);
      double v2 = vel2(v, th, m1, m2);
      double v1 = vel1(v, v2, m1, m2);
      double ph = phi(v, v2, th, m1, m2);


      double x_m2 = 15;
      double y_m2 = 0;

      double x_m1 = 0;
      double y_m1 = y_m2 - d;

      double pix_m1 = x_m1;
      double piy_m1 = y_m1;

      double pix_m2 = x_m2;
      double piy_m2 = y_m2;

         fprintf(pfile, "Bola 1_x , Bola 1_y\n");
         while(colision(x_m1, x_m2, y_m1, y_m2) - (r1 + r2) > 1)
          {
            x_m1 = xf_m(0, v, dt);
            y_m1 = y_m2 - d;
            fprintf(pfile, "%f , %f\n", x_m1, y_m1);
            pix_m1 = x_m1;
            dt+=0.1;
          }
         dt = 0.1;
         fprintf(pfile, ", , Bola 1_x , Bola 1_y, , Bola 2_x, Bola 2_y\n");
         while(dt <= 8.0)
          {
            x_m1 = v1*cos(ph)*dt + pix_m1;
            y_m1 = v1*-sin(ph)*dt + piy_m1;

            x_m2 = v2*cos(th)*dt + pix_m2;
            y_m2 = v2*sin(th)*dt + piy_m2;
            fprintf(pfile, ", ,%f, %f, , %f, %f\n", x_m1, y_m1, x_m2, y_m2);
            dt += 0.1;
          }
         fclose(pfile);
   }