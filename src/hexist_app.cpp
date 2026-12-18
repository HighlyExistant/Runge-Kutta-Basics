#include <hexist_app.hpp>
#include <matplot/matplot.h>
namespace hexist
{
    std::pair<std::vector<double>, std::vector<double>> HeApp::generate(double initial, std::function<double(double)> derivative)
    {
        // Generate values of x
        std::vector<double> x{};
        for (size_t i = 0; i < this->m_samples; i++)
        {
            x.push_back(i * this->m_info.dt);
        }
        // Set initial values for Runge-Kutta
        double t = 0.0;
        double f_t = initial;
        // Generate values of y
        std::vector<double> y{};
        for (auto &&i: x)
        {
            y.push_back(f_t);
            f_t = hexist::runge_kutta(this->m_info, t, f_t, derivative);
        }
        return { x, y };
    }
    std::tuple<std::vector<double>, std::vector<double>, double> HeApp::generate_error_graph(double initial, std::function<double(double)> derivative, std::function<double(double)> func) {
        // Generate values of x
        std::vector<double> x{};
        for (size_t i = 0; i < this->m_samples; i++)
        {
            x.push_back(i * this->m_info.dt);
        }
        // Set initial values for Runge-Kutta
        double t = 0.0;
        double f_t = initial;
        // Generate error values of y
        std::vector<double> y{};
        double largest_error = 0.0;
        for (auto &&i: x)
        {
            double error = abs(f_t-func(t));
            if (largest_error < error)
            {
                largest_error = error;
            }
            
            y.push_back(error);
            f_t = hexist::runge_kutta(this->m_info, t, f_t, derivative);
        }
        return { x, y, largest_error };
    }
} // namespace hexist
