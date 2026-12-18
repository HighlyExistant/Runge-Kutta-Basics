#pragma once
#include <functional>

namespace hexist
{
    enum class RungeKuttaMethod
    {
        RK1,
        RK2,
        RK4
    };
    int method_to_int(RungeKuttaMethod method);
    
    struct RungeKuttaInfo
    {
        RungeKuttaMethod method = RungeKuttaMethod::RK4;
        double dt = 0.01;
    };

    /// @brief predicts the next value of the function at some step dt. More formally predicts $f(t+dt)$
    /// @param info provides information such as which iteration of runge-kutta to use, and the amount
    ///             of time to step through.
    /// @param f_t value of f at t, which is the function we wish to predict.
    /// @param f_prime the derivative of f.
    /// @return the predicted value of f.
    double runge_kutta(RungeKuttaInfo &info, double &t, double f_t, std::function<double(double)> f_prime);

} // namespace hexist
