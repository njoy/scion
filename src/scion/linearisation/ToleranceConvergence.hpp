#ifndef NJOY_SCION_LINEARISATION_TOLERANCECONVERGENCE
#define NJOY_SCION_LINEARISATION_TOLERANCECONVERGENCE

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
   *  @brief A convergence functor
   *
   *  This functor class can be used to ensure convergence of the linearisation
   *  process using a relative tolerance criterion, normalized by the reference
   *  value, with the threshold acting as an absolute difference floor when the
   *  reference value is close to zero. With this functor, a trial value and
   *  reference value are considered converged if:
   *    abs( trial - reference ) < max( abs( reference ) * tolerance, threshold )
   */
  template< typename X, typename Y = X >
  class ToleranceConvergence : public ConvergenceBase< ToleranceConvergence< X, Y >, X, Y > {

    /* type aliases */

    using Parent = ConvergenceBase< ToleranceConvergence< X, Y >, X, Y >;
    using T = decltype( std::declval< Y >() / std::declval< Y >() );

    /* friend declarations */

    friend Parent;

    /* fields */

    T tolerance_;
    Y threshold_;

    /* auxiliary function */

    /* interface implementation functions */

    /**
     *  @brief Verify convergence of the linearisation using a simple tolerance
     *
     *  @param[in] trial        the trial value to be tested
     *  @param[in] reference    the reference value to be tested against
     *
     *  The last 4 arguments imposed by the ConvergenceBase class are not used.
     */
    bool hasConverged( const Y& trial, const Y& reference,
                       const X&      , const X&          ,
                       const Y&      , const Y&            ) const {

      if ( trial == reference ) {

        return true;
      }

      const auto diff = std::abs( trial - reference );
      const auto norm = std::abs( reference );
      return diff < std::max( this->tolerance() * norm, this->threshold() );
    }

  public:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param tolerance   the relative linearisation tolerance
     *  @param threshold   the lowest allowed absolute difference
     */
    ToleranceConvergence( const T& tolerance = T( 0.001 ),
                          const Y& threshold = Y( 1e-10 ) ) :
      tolerance_( tolerance ), threshold_( threshold ) {}

    /* methods */

    /**
     *  @brief Return the relative linearisation tolerance
     */
    const T& tolerance() const {

      return this->tolerance_;
    }

    /**
     *  @brief Return the absolute linearisation threshold
     */
    const Y& threshold() const {

      return this->threshold_;
    }

    using Parent::operator();
  };

} // linearisation namespace
} // scion namespace
} // njoy namespace

#endif
