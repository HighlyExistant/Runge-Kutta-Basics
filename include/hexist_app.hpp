#pragma once
#include <matplot/matplot.h>
#include <runge_kutta.hpp>
#include <stdint.h>
namespace hexist
{
    class HeApp
    {
    private:
        RungeKuttaInfo m_info{};
        uint32_t m_samples = 10;
    public:
        HeApp() {}
        ~HeApp() {}
        inline RungeKuttaMethod rk_method() const noexcept { return this->m_info.method; }
        inline void set_rk_method(RungeKuttaMethod method) noexcept { this->m_info.method = method; }
        inline void set_dt(double dt) noexcept { this->m_info.dt = dt; }
        inline void set_samples(uint32_t samples) noexcept { this->m_samples = samples; }
        std::pair<std::vector<double>, std::vector<double>> generate(double initial, std::function<double(double)> derivative);
        std::pair<std::vector<double>, std::vector<double>> generate(double initial, double(*derivative)(double)) {
            return this->generate(initial, [&](double value){
                return derivative(value);
            });
        }
        std::tuple<std::vector<double>, std::vector<double>, double> generate_error_graph(double initial, std::function<double(double)> derivative, std::function<double(double)> func);
        std::tuple<std::vector<double>, std::vector<double>, double> generate_error_graph(double initial, double(*derivative)(double), double(*func)(double)) {
            return this->generate_error_graph(initial, [&](double value){
                return derivative(value);
            }, [&](double value){
                return func(value);
            });
        }
        std::tuple<std::vector<double>, std::vector<double>, double> generate_error_graph(double initial, std::function<double(double)> derivative, double(*func)(double)) {
            return this->generate_error_graph(initial, derivative, [&](double value){
                return func(value);
            });
        }
    };
} // namespace hexist
