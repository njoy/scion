#ifndef NJOY_SCION_MATH_WEIGHTFUNCTIONBASE
#define NJOY_SCION_MATH_WEIGHTFUNCTIONBASE

// system includes
#include <cassert>
#include <type_traits>
#include <utility>

// other includes
#include "scion/interpolation/Panel.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/integration/AdaptiveGaussLobatto.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Base class for a weight function w(x)
   *
   *  This base class provides the interface for analytical weight functions used in
   *  integration of tabulated data. Weight functions can be used to calculate
   *  integrals of the form w(x) f(x) dx where f(x) is tabulated data. The left and right
   *  boundaries of the panels do not have to be equal to the limits a and b of the integral,
   *  but those limits must lie within each panel.
   *
   *  Any class deriving from this base class must implement an evaluate() and can
   *  implement calculateIntegral() for any combination of panels. If the derived class does
   *  not implement these, calculateIntegral() will default to numerical integration using
   *  adaptive Gauss-Lobatto quadrature.
   *
   *  It is important to note that calculateIntegral() should use the panel's values at the
   *  integration limits a and b instead of the panel yLeft() and yRight() values.
   */
  template < typename Derived, typename X, typename W,
             typename T = decltype( std::declval< X >() / std::declval< X >() ) >
  class WeightFunctionBase {

    /* fields */

    T tolerance_;

  protected:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param tolerance   the targeted numerical integration tolerance (default 1e-8)
     */
    WeightFunctionBase( T tolerance = T( 1e-8 ) ) :
      tolerance_( std::move( tolerance ) ) {}

    WeightFunctionBase( const WeightFunctionBase& ) = default;
    WeightFunctionBase( WeightFunctionBase&& ) = default;

    WeightFunctionBase& operator=( const WeightFunctionBase& ) = default;
    WeightFunctionBase& operator=( WeightFunctionBase&& ) = default;

    /* default implementation for imposed interface functions */

    /**
     *  @brief Integrate w(x) * f(x) * ... * g(x) for any number of tabulated functions
     *
     *  This is the default implementation that uses adaptive Gauss-Lobatto
     *  quadrature. Omitting the implementation of this function in the derived
     *  class will lead to this function to be called instead.
     *
     *  @param a        the lower limit of the integral
     *  @param b        the upper limit of the integral
     *  @param panels   the panel instances for each tabulated function f(x), ..., g(x)
     */
    template < typename... Panels,
               typename I = decltype( ( ( std::declval< X >() * std::declval< W >() )
                                        * ... * std::declval< typename Panels::YType >() ) ) >
    I calculateIntegral( const X& a, const X& b, const Panels&... panels ) const {

      if ( a == b ) {

        return I( 0 );
      }
      else {

        using F = std::decay_t< decltype( ( std::declval< W >() * ... * std::declval< typename Panels::YType >() ) ) >;
        integration::AdaptiveGaussLobatto< X, F > integrator;
        auto functor = [&] ( const X& x ) { return ( this->operator()( x ) * ... * panels( x ) ); };
        return integrator( functor, a, b, this->tolerance() );
      }
    }

    /**
     *  @brief Integrate w(x) * f(x) * g(x) with f(x) a histogram
     *
     *  This function simplifies the integral function by multiplying the constant value
     *  of f(x) with w(x) g(x).
     *
     *  @param a        the lower limit of the integral
     *  @param b        the upper limit of the integral
     *  @param f        the first panel
     *  @param g        the second panel
     */
    template < typename FY, typename GPanel,
               typename I = decltype( std::declval< X >() * std::declval< W >()
                                      * std::declval< FY >() * std::declval< typename GPanel::YType >() ) >
    I calculateIntegral( const X& a, const X& b,
                         const interpolation::Panel< interpolation::Histogram, X, FY >& f, const GPanel& g ) const {

      return f.yLeft() * this->integral( a, b, g );
    }

    /**
     *  @brief Integrate w(x) * f(x) * g(x) with both f(x) and g(x) log-lin panels
     *
     *  This function simplifies the integral function by folding f(x) and g(x) into a
     *  single log-lin panel.
     *
     *  @param a   the lower limit of the integral
     *  @param b   the upper limit of the integral
     *  @param f   the first panel
     *  @param g   the second panel
     */
    template < typename FY, typename GY >
    auto calculateIntegral( const X& a, const X& b,
                            const interpolation::Panel< interpolation::LogarithmicLinear, X, FY >& f,
                            const interpolation::Panel< interpolation::LogarithmicLinear, X, GY >& g ) const {

      using Y = decltype( std::declval< FY >() * std::declval< GY >() );
      return this->integral( a, b,
                             interpolation::Panel< interpolation::LogarithmicLinear, X, Y >(
                                 a, b, f( a ) * g( a ), f( b ) * g( b ) ) );
    }

    /**
     *  @brief Integrate w(x) * f(x) * g(x) with both f(x) and g(x) log-log panels
     *
     *  This function simplifies the integral function by folding f(x) and g(x) into a
     *  single log-log panel.
     *
     *  @param a        the lower limit of the integral
     *  @param b        the upper limit of the integral
     *  @param f        the first panel
     *  @param g        the second panel
     */
    template < typename FY, typename GY >
    auto calculateIntegral( const X& a, const X& b,
                            const interpolation::Panel< interpolation::LogarithmicLogarithmic, X, FY >& f,
                            const interpolation::Panel< interpolation::LogarithmicLogarithmic, X, GY >& g ) const {

      using Y = decltype( std::declval< FY >() * std::declval< GY >() );
      return this->integral( a, b,
                             interpolation::Panel< interpolation::LogarithmicLogarithmic, X, Y >(
                                 a, b, f( a ) * g( a ), f( b ) * g( b ) ) );
    }

  public:

    /* type aliases */

    using XType = X;
    using YType = W;

    /* methods */

    /**
     *  @brief Return the targeted numerical integration tolerance
     */
    const T& tolerance() const noexcept {

      return this->tolerance_;
    }

    /**
     *  @brief Evaluate the weight function for a value of x
     *
     *  @param x   the value to be evaluated
     */
    W operator()( const X& x ) const {

      return static_cast< const Derived* >( this )->evaluate( x );
    }

    /**
     *  @brief Integrate w(x) * f(x) * ... * g(x) for any number of tabulated functions
     *
     *  This is the default implementation that uses adaptive Gauss-Lobatto
     *  quadrature. Omitting the implementation of this function in the derived
     *  class will lead to this function to be called instead.
     *
     *  @param a        the lower limit of the integral
     *  @param b        the upper limit of the integral
     *  @param panels   the panel instances for each tabulated function f(x), ..., g(x)
     */
    template < typename... Panels,
               typename I = decltype( ( ( std::declval< X >() * std::declval< W >() )
                                        * ... * std::declval< typename Panels::YType >() ) ) >
    I integral( const X& a, const X& b, const Panels&... panels ) const {

      assert( ( ( a >= panels.xLeft() && b <= panels.xRight() ) && ... ) );

      return static_cast< const Derived* >( this )->calculateIntegral( a, b, panels... );
    }

    /**
     *  @brief Integrate w(x) * f(x) * g(x)
     *
     *  This function swaps the panels if the panel for g(x) has an interpolation type
     *  that is less than the panel for f(x). This allows us to implement a subset of
     *  override functions in the derived class instead of the full matrix for 2 panels.
     *
     *  @param a   the lower limit of the integral
     *  @param b   the upper limit of the integral
     *  @param f   the first panel
     *  @param g   the second panel
     */
    template < typename FPanel, typename GPanel,
               typename I = decltype( std::declval< X >() * std::declval< W >()
                                      * std::declval< typename FPanel::YType >() * std::declval< typename GPanel::YType >() ) >
    I integral( const X& a, const X& b, const FPanel& f, const GPanel& g ) const {

      assert( ( a >= f.xLeft() && b <= f.xRight() ) && ( a >= g.xLeft() && b <= g.xRight() ) );

      if constexpr ( GPanel::type() < FPanel::type() ) {

        return static_cast< const Derived* >( this )->calculateIntegral( a, b, g, f );
      }
      else {

        return static_cast< const Derived* >( this )->calculateIntegral( a, b, f, g );
      }
    }
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
