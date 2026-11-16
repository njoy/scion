#ifndef NJOY_SCION_MATH_LINEARLINEARTABLE
#define NJOY_SCION_MATH_LINEARLINEARTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/linearisation/ToleranceConvergence.hpp"
#include "scion/math/SingleTableBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,y data with linear-linear interpolation (y is linear in x)
   *
   *  The LinearLinearTable is templatised on the container type used for the
   *  x and y values in addition to the actual x and y types. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class LinearLinearTable :
    public SingleTableBase< LinearLinearTable< X, Y, XContainer, YContainer >,
                            interpolation::LinearLinear, X, Y, XContainer, YContainer > {

    /* friend declarations */

    friend class SingleTableBase< LinearLinearTable< X, Y, XContainer, YContainer >,
                                  interpolation::LinearLinear, X, Y, XContainer, YContainer >;

    /* type aliases */

    using Parent = SingleTableBase< LinearLinearTable< X, Y, XContainer, YContainer >,
                                    interpolation::LinearLinear, X, Y, XContainer, YContainer >;

    /* fields */

    /* auxiliary function */

    /* interface implementation functions - inherited from the parent class */

    using Parent::interpolate;
    using Parent::makePanel;

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;
    using typename Parent::PanelType;
    using typename Parent::XType;
    using typename Parent::YType;

    /* constructor */

    LinearLinearTable( const LinearLinearTable& ) = default;
    LinearLinearTable( LinearLinearTable&& ) = default;

    LinearLinearTable& operator=( const LinearLinearTable& ) = default;
    LinearLinearTable& operator=( LinearLinearTable&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param y        the y values of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LinearLinearTable( XContainer x, YContainer y, bool verify = true ) :
      Parent( std::move( x ), std::move( y ), verify ) {}

    /* methods */

    using Parent::interpolation;
    using Parent::x;
    using Parent::y;
    using Parent::numberPoints;

    using Parent::numberPanels;
    using Parent::panel;

    /**
     *  @brief Linearise the table and return a LinearLinearTable
     *
     *  Note: this function returns a copy of the original table.
     *
     *  @param[in] convergence    the linearisation convergence criterion (default 0.1 %)
     */
    template < typename Convergence = linearisation::ToleranceConvergence< X, Y > >
    std::pair< std::vector< X >, std::vector< Y > >
    linearise( Convergence&& = Convergence() ) const {

      return { std::vector< X >{ this->x().begin(), this->x().end() },
               std::vector< Y >{ this->y().begin(), this->y().end() } };
    }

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
