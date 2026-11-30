#ifndef NJOY_SCION_INTERPOLATION_LOGARITHMICLINEAR
#define NJOY_SCION_INTERPOLATION_LOGARITHMICLINEAR

// system includes
#include <cmath>
#include <complex>

// other includes
#include "scion/interpolation/InterpolatorBase.hpp"

namespace njoy {
namespace scion {
namespace interpolation {

  /**
   *  @class
   *  @brief Logarithmic-linear interpolation (ln(y) is linear in x)
   */
  class LogarithmicLinear : public InterpolatorBase< LogarithmicLinear > {

    /* friend declarations */
    friend class InterpolatorBase< LogarithmicLinear >;

    /* interface implementation functions */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType enumerator() noexcept {

      return InterpolationType::LogLinear;
    }

    /**
     *  @brief Perform logarithmic-linear interpolation (ln(y) is linear in x)
     *
     *  @param[in] x        the value of x
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    template < typename X, typename Y >
    Y interpolate( const X& x,
                   const X& xLeft, const X& xRight,
                   const Y& yLeft, const Y& yRight ) const noexcept {

      if ( x == xLeft ) {

        return yLeft;
      }
      else if ( x == xRight ) {

        return yRight;
      }
      else {

        return yLeft * std::exp( std::log( yRight / yLeft )
                                 * ( x - xLeft ) / ( xRight - xLeft ) );
      }
    }

  public:

    using InterpolatorBase::type;
    using InterpolatorBase::operator();
  };

  // interpolation function
  static constexpr LogarithmicLinear loglin;

} // interpolation namespace
} // scion namespace
} // njoy namespace

#endif
