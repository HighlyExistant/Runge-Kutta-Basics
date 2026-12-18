#define _USE_MATH_DEFINES
#include <hexist_app.hpp>
#include <matplot/matplot.h>
#include <cmath>
#include <string>
void plot_rk_graphs(hexist::HeApp &app, double domain)
{
    auto [x, y] = app.generate(0.0, cos);
    auto [x1, y1] = app.generate(1.0, [=](double value)
                                 { return -sin(value); });
    matplot::plot(x, y, "o-g")->line_width(2.0);
    matplot::sgtitle("Runge-Kutta " + matplot::num2str(hexist::method_to_int(app.rk_method())));
    matplot::hold(true);
    matplot::plot(x1, y1, "o-r")->line_width(1.0);
    matplot::axis({0.0, domain, -1.5, 1.5});
}
void plot_actual_graphs(hexist::HeApp &app, double domain)
{
    auto x = matplot::linspace(0, domain);
    auto y = matplot::transform(x, [](double x)
                                { return sin(x); });
    auto y1 = matplot::transform(x, [](double x)
                                 { return cos(x); });
    matplot::plot(x, y, "--g")->line_width(2.0);
    matplot::sgtitle("Runge-Kutta " + matplot::num2str(hexist::method_to_int(app.rk_method())) + " Comparacion");
    matplot::hold(true);
    matplot::plot(x, y1, "--r")->line_width(1.0);

    matplot::axis({0.0, domain, -1.5, 1.5});
}
void plot_error_graphs(hexist::HeApp &app, double domain, double *error_sine, double *error_cosine)
{
    auto [x, y, error_sin] = app.generate_error_graph(0.0, cos, sin);
    auto [x1, y1, error_cos] = app.generate_error_graph(1.0, [=](double value)
                                             { return -sin(value); }, cos);
    *error_sine = error_sin;
    *error_cosine = error_cos;
    matplot::plot(x, y, "-g")->line_width(2.0);
    matplot::sgtitle("Runge-Kutta " + matplot::num2str(hexist::method_to_int(app.rk_method())) + " Errores");
    matplot::hold(true);
    matplot::plot(x1, y1, "-r")->line_width(1.0);
    matplot::axis({0.0, domain, -1.5, 1.5});
}
int main(int argc, char *argv[])
{
    uint32_t samples = 15;
    double domain = M_PI * 2.0;
    if (argc >= 2)
    {
        try {
            samples = std::stoi(argv[1]);
        } catch (std::exception e) {
            samples = 15;
        }
    }
    if (argc >= 3)
    {
        try {
            domain = std::stod(argv[2]);
        } catch (std::exception e) {
            domain = M_PI * 2.0;
        }
    }
    if (samples >= 1000)
    {
        samples = 1000;
    }
    if (domain >= M_PI * 50.0)
    {
        domain = M_PI * 50.0;
    }
    double dt = (domain) / static_cast<double>(samples);
    std::cout << "Corriendo con:\n";
    std::cout << "Muestras: " << samples << '\n';
    std::cout << "dt: " << dt << '\n';
    std::cout << "dominio: [0.0, " << domain << ']' << '\n';
    
    hexist::HeApp app = hexist::HeApp();
    app.set_dt(dt);
    app.set_samples(samples);

    { // RK1
        // Plot the Runge-Kutta 1 graphs of cosine and sine in the range of [0, 2pi]
        app.set_rk_method(hexist::RungeKuttaMethod::RK1);
        plot_rk_graphs(app, domain);
        std::cout << "Graficas generadas por Runge-Kutta 1." << '\n';
        matplot::show();

        // Plot the standard library cosine and sine in the range of [0, 2pi] for comparison
        plot_actual_graphs(app, domain);
        std::cout << "Graficas de seno y coseno" << '\n';
        matplot::show();

        matplot::cla();
        // Plot error of sine and cosine in the range of [0, 2pi]
        double error_sine;
        double error_cosine;
        plot_error_graphs(app, domain, &error_sine, &error_cosine);
        std::cout << "Graficas de errores entre las dos graficas" << '\n';
        std::cout << "Mayor error en seno: " << error_sine << '\n';
        std::cout << "Mayor error en coseno: " << error_cosine << '\n';
        matplot::show();
    }
    matplot::cla();
    { // RK2
        // Plot the Runge-Kutta 2 graphs of cosine and sine in the range of [0, 2pi]
        app.set_rk_method(hexist::RungeKuttaMethod::RK2);
        plot_rk_graphs(app, domain);
        std::cout << "Graficas generadas por Runge-Kutta 2." << '\n';
        matplot::show();

        // Plot the standard library cosine and sine in the range of [0, 2pi] for comparison
        plot_actual_graphs(app, domain);
        std::cout << "Graficas de seno y coseno" << '\n';
        matplot::show();

        matplot::cla();
        // Plot error of sine and cosine in the range of [0, 2pi]
        double error_sine;
        double error_cosine;
        plot_error_graphs(app, domain, &error_sine, &error_cosine);
        std::cout << "Graficas de errores entre las dos graficas" << '\n';
        std::cout << "Mayor error en seno: " << error_sine << '\n';
        std::cout << "Mayor error en coseno: " << error_cosine << '\n';
        matplot::show();
    }
    
    matplot::cla();
    { // RK4
        // Plot the Runge-Kutta 4 graphs of cosine and sine in the range of [0, 2pi]
        app.set_rk_method(hexist::RungeKuttaMethod::RK4);
        plot_rk_graphs(app, domain);
        std::cout << "Graficas generadas por Runge-Kutta 4." << '\n';
        matplot::show();

        // Plot the standard library cosine and sine in the range of [0, 2pi] for comparison
        plot_actual_graphs(app, domain);
        std::cout << "Graficas de seno y coseno" << '\n';
        matplot::show();

        matplot::cla();
        // Plot error of sine and cosine in the range of [0, 2pi]
        double error_sine;
        double error_cosine;
        plot_error_graphs(app, domain, &error_sine, &error_cosine);
        std::cout << "Graficas de errores entre las dos graficas" << '\n';
        std::cout << "Mayor error en seno: " << error_sine << '\n';
        std::cout << "Mayor error en coseno: " << error_cosine << '\n';
        matplot::show();
    }
    return 0;
}