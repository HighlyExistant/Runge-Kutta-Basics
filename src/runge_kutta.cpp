#include <runge_kutta.hpp>
namespace hexist
{
    int method_to_int(RungeKuttaMethod method)
    {
        switch (method)
        {
        case RungeKuttaMethod::RK1:
            return 1;
        case RungeKuttaMethod::RK2:
            return 2;
        case RungeKuttaMethod::RK4:
            return 4;
        default:
            return 0;
        }
    }
    double runge_kutta(RungeKuttaInfo &info, double &t, double f_t, std::function<double(double)> f_prime) {
        double value = 0.0;
        switch (info.method)
        {
        case RungeKuttaMethod::RK1:
            value = f_t + f_prime(t)*info.dt;
            break;
        case RungeKuttaMethod::RK2:
            value = f_t + f_prime(t+(info.dt*0.5))*info.dt;
            break;
        default:
        case RungeKuttaMethod::RK4:
            double k1 = f_prime(t);
            // Theres a repeated computation here, but
            // I will leave it in purely because its similar
            // to how runge-kutta does it. I assume the compiler
            // is smart enough to optimize it anyways.
            double k2 = f_prime(t+(info.dt*0.5));
            double k3 = f_prime(t+(info.dt*0.5));
            double k4 = f_prime(t+info.dt);
            value = f_t + info.dt*(1.0/6.0)*(k1+2.0*k2+2.0*k3+k4);
            break;
        }
        t += info.dt;
        return value;
    }
} // namespace hexist
