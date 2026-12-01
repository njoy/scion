#ifndef NJOY_SCION_INTERPOLATION_LOGARITHMICLOGARITHMIC
#define NJOY_SCION_INTERPOLATION_LOGARITHMICLOGARITHMIC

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
   *  @brief Logarithmic-logarithmic interpolation (ln(y) is linear in ln(x))
   */
  class LogarithmicLogarithmic : public InterpolatorBase< LogarithmicLogarithmic > {

    /* friend declarations */
    friend class InterpolatorBase< LogarithmicLogarithmic >;

    /* interface implementation functions */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType enumerator() noexcept {

      return InterpolationType::LogLog;
    }

    /**
     *  @brief Perform logarithmic-logarithmic interpolation (ln(y) is linear in ln(x))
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

        return yLeft * std::exp( std::log( x / xLeft )
                                 * std::log( yRight / yLeft )
                                 / std::log( xRight / xLeft ) );
      }
    }

  public:

    using InterpolatorBase::type;
    using InterpolatorBase::operator();
  };

  // interpolation function
  static constexpr LogarithmicLogarithmic loglog;

} // interpolation namespace
} // scion namespace
} // njoy namespace

#endif
