#ifndef NJOY_SCION_MATH_COULOMBPENETRABILITYTABLE
#define NJOY_SCION_MATH_COULOMBPENETRABILITYTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/CoulombPenetrability.hpp"
#include "scion/math/SingleTableBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,y data with Coulomb penetrability interpolation
   *
   *  The CoulombPenetrabilityTable is constructed with the threshold value
   *  and that becomes an attribute of the table object.
   */
  template < typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class CoulombPenetrabilityTable :
    public SingleTableBase< CoulombPenetrabilityTable< X, Y, XContainer, YContainer >,
                            interpolation::CoulombPenetrability, X, Y, XContainer, YContainer > {

    /* friend declarations */

    friend class SingleTableBase< CoulombPenetrabilityTable< X, Y, XContainer, YContainer >,
                                  interpolation::CoulombPenetrability, X, Y, XContainer, YContainer >;

    /* type aliases */

    using Parent = SingleTableBase< CoulombPenetrabilityTable< X, Y, XContainer, YContainer >,
                                    interpolation::CoulombPenetrability, X, Y, XContainer, YContainer >;

    /* fields */

    X threshold_;

    /* auxiliary function */

    static void verifyTable( const XContainer& x, const X& threshold ) {

      // check the x values are above the threshold

      auto iter = x.begin();
      if ( *iter <= threshold ) {

        Log::error( "The x values cannot be less than the threshold value" );
        throw std::exception();
      }
    }

    /* interface implementation functions */

    /**
     *  @brief Interpolate
     *
     *  @param[in] x        the value of x
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    Y interpolate( const X& x,
                   const X& xLeft, const X& xRight,
                   const Y& yLeft, const Y& yRight ) const noexcept {

      return InterpolatorType{}( x, xLeft, xRight, yLeft, yRight, this->threshold() );
    }

    /**
     *  @brief Create an interpolation panel
     *
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    interpolation::Panel< interpolation::CoulombPenetrability, X, Y >
    makePanel( const X& xLeft, const X& xRight,
               const Y& yLeft, const Y& yRight ) const noexcept {

      return { xLeft, xRight, yLeft, yRight, this->threshold() };
    }

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;
    using typename Parent::PanelType;
    using typename Parent::XType;
    using typename Parent::YType;

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param x           the x values of the tabulated data
     *  @param y           the y values of the tabulated data
     *  @param threshold   the threshold value
     *  @param verify      flag to indicate whether or not to perform verification tests (default true)
     */
    CoulombPenetrabilityTable( XContainer x, YContainer y, X threshold, bool verify = true ) :
        Parent( std::move( x ), std::move( y ), verify ),
        threshold_( std::move( threshold ) ) {

      verifyTable( this->x(), this->threshold() );
    }

    CoulombPenetrabilityTable( const CoulombPenetrabilityTable& ) = default;
    CoulombPenetrabilityTable( CoulombPenetrabilityTable&& ) = default;

    CoulombPenetrabilityTable& operator=( const CoulombPenetrabilityTable& ) = default;
    CoulombPenetrabilityTable& operator=( CoulombPenetrabilityTable&& ) = default;

    /**
     *  @brief Return the threshold value
     */
    const X& threshold() const noexcept {

      return this->threshold_;
    }

    using Parent::interpolation;
    using Parent::x;
    using Parent::y;
    using Parent::numberPoints;

    using Parent::numberPanels;
    using Parent::panel;

    using Parent::linearise;
    using Parent::operator();
    using Parent::lowerLimit;
    using Parent::upperLimit;
    using Parent::isInside;
    using Parent::isContained;

    using Parent::integrate;
    using Parent::cumulativeIntegrate;
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
