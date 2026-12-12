#ifndef NJOY_SCION_LINEARISATION_INTEGRALCONVERGENCE
#define NJOY_SCION_LINEARISATION_INTEGRALCONVERGENCE

// system includes
#include <algorithm>
#include <cmath>
#include <utility>

// other includes
#include "scion/linearisation/ConvergenceBase.hpp"

namespace njoy {
namespace scion {
namespace linearisation {

  /**
   *  @class
   *  @brief A convergence functor based on an integral error
   *
   *  This functor class can be used to ensure convergence of the linearisation
   *  process when the linearised function is going to be integrated. A trial
   *  value and reference value are considered converged if:
   *    abs( trial - reference ) < max( abs( reference ) * tolerance,
   *                                    tolerance * norm / length )
   *
   *  The norm N is an estimate of the L1 norm of the function over the domain
   *  (i.e. the integral of abs( f )) and the length L is the domain length.
   *  the length of the domain.
   *
   *  The L1 norm is used instead of the integral of the function because the
   *  integral of a function that changes sign can cancel (e.g. the integral of
   *  sin(x) over [0, 2 pi] is zero), which would remove the floor entirely.
   *
   *  For any split point p in a panel [a, b], adding p to the panel changes
   *  the trapezoid integral by exactly 0.5 * ( b - a ) * ( reference - trial ).
   *  When the panel is accepted, the point p is discarded and the error on the
   *  integral is equal to k times that change. It can be shown that when the
   *  function is either above or below the linear interpolation over the panel
   *  and the split point is close to the largest deviation of the function
   *  from the linear interpolation, k is at most 2. Every accepted panel
   *  therefore contributes at most
   *    tolerance * ( b - a ) * max( abs( f ), N / L )
   *  to the error on the integral, so that the total error is bounded by
   *    tolerance * ( integral of abs( f ) + N ) = 2 * tolerance * N
   *  when N is the integral of abs( f ). If the split point misses the largest
   *  deviation, k can be larger.
   *
   *  Since the norm sets the error budget, overestimation of the norm relaxes
   *  the convergence criterion while an underestimation will tighten it. The
   *  trapezoid integral of abs( f ) on the initial grid can be used as the norm
   *  but only when that grid already resolves the function relatively well. The
   *  norm can also be derived from physics, etc. A norm equal to zero is allowed:
   *  the criterion then reduces to a pure relative tolerance.
   *
   *  ToleranceConvergence should be used instead of this integral convergence when
   *  the linearised function itself is the desired result (and not its integral),
   *  as the tails of the function then require a pointwise accuracy.
   */
  template< typename X, typename Y = X >
  class IntegralConvergence : public ConvergenceBase< IntegralConvergence< X, Y >, X, Y > {

    /* type aliases */

    using Parent = ConvergenceBase< IntegralConvergence< X, Y >, X, Y >;
    using T = decltype( std::declval< Y >() / std::declval< Y >() );
    using I = decltype( std::declval< X >() * std::declval< Y >() );

    /* friend declarations */

    friend Parent;

    /* fields */

    I norm_;
    X length_;
    T tolerance_;

    /* auxiliary function */

    /* interface implementation functions */

    /**
     *  @brief Verify convergence of the linearisation using the integral error budget
     *
     *  @param[in] trial        the trial value to be tested
     *  @param[in] reference    the reference value to be tested against
     *
     *  The last 4 arguments imposed by the ConvergenceBase class are not used.
     */
    bool hasConverged( const Y& trial, const Y& reference,
                       const X&      , const X&          ,
                       const Y&      , const Y&            ) const {

      const auto diff = std::abs( trial - reference );
      const auto relative = this->tolerance() * std::abs( reference );
      const auto floor = this->tolerance() * this->norm() / this->length();
      return diff < std::max( relative, floor );
    }

  public:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param norm        an estimate of the integral of abs( f ) over the domain
     *  @param length      the length of the domain
     *  @param tolerance   the relative linearisation tolerance
     */
    IntegralConvergence( const I& norm, const X& length,
                         const T& tolerance = T( 0.001 ) ) :
      norm_( norm ), length_( length ), tolerance_( tolerance ) {}

    /* methods */

    /**
     *  @brief Return the estimate of the integral of abs( f ) over the domain
     */
    const I& norm() const {

      return this->norm_;
    }

    /**
     *  @brief Return the length of the domain
     */
    const X& length() const {

      return this->length_;
    }

    /**
     *  @brief Return the relative linearisation tolerance
     */
    const T& tolerance() const {

      return this->tolerance_;
    }

    using Parent::operator();
  };

} // linearisation namespace
} // scion namespace
} // njoy namespace

#endif
