#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double theta(double d, double r1, double r2, double ap);
double vel2(double v, double th, double m1, double m2);
double vel1(double v, double v2, double m1, double m2);
double phi(double v, double v2, double th, double ap, double m1, double m2);
double xf_m(double xi, double vxi, double dt);
double colision(double x1, double x2, double y1, double y2);

// Parámetros
double theta(double d, double r1, double r2, double ap)
 {
    return(asin(d/(r1 + r2)) + ((ap*M_PI)/180));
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

double phi(double v, double v2, double th, double ap, double m1, double m2)
 {
   double M = m2/m1;
    return(asin(((v*sin(th)*cos(th)*2)/((1.0 + M)*sqrt((v*v - v2*v2*M))))) + ((ap*M_PI)/180));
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
    double d = 2.0;
    double ap;

    double r1 = 2.0;
    double r2 = 5.0;
    double m1 = 2.0;
    double m2 = 5.0;

    double dt = 0.01;

    FILE *pfile = fopen("C:\\Users\\52487\\Desktop\\BILLAR\\Choque_nofrontal.csv", "wt");


      double th = theta(d, r1, r2, ap);
      double v2 = vel2(v, th, m1, m2);
      double v1 = vel1(v, v2, m1, m2);
      double ph = phi(v, v2, th, ap, m1, m2);
      


      double x_m2 = 15;
      double y_m2 = 4;
      double x_m1 = 3;
      double y_m1 = y_m2 - d;

      double t2 = 0.01;

      double pix_m1 = x_m1;
      double piy_m1 = y_m1;

      double pix_m2 = x_m2;
      double piy_m2 = y_m2;

      double alpha_max;
      double alpha_min;

      fprintf(pfile,"alpha , theta , phi\n");
        for(ap = 89.0; ap >= -89; ap--)
        {
            dt = 0.01;

            double alpha_max = -89;
            double alpha_min = 89;

            double x_m1 = 3;
            double y_m1 = y_m2 - d;

            double alpha = ((ap*M_PI)/180);

         while(x_m1 < x_m2)
          {
            x_m1 = v*cos(alpha)*dt + pix_m1;
            y_m1 = -v*sin(alpha)*dt + piy_m1;

            if(colision(x_m1, x_m2, y_m1, y_m2) - (r1 + r2) < 0 && alpha_max != ap && alpha_min != ap)
             {

                th = theta(d, r1, r2, ap);
                ph = phi(v, v2, th, ap, m1, m2);

                if(alpha_max <= ap)
                 {
                    alpha_max = ap;
                 }
                if(alpha_min >= ap)
                 {
                    alpha_min = ap;
                 }
                fprintf(pfile,"%f , %f, %f\n", ap, th*180/M_PI, ph*180/M_PI);
             }
            dt+=0.01;
          }
        }
         fclose(pfile);     
   }