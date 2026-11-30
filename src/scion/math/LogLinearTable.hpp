#ifndef NJOY_SCION_MATH_LOGLINEARTABLE
#define NJOY_SCION_MATH_LOGLINEARTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/math/SingleTableBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,y data with log-linear interpolation (ln(y) is linear in x)
   *
   *  The LogLinearTable is templatised on the container type used for the
   *  x and y values in addition to the actual x and y types. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class LogLinearTable :
    public SingleTableBase< LogLinearTable< X, Y, XContainer, YContainer >,
                            interpolation::LogarithmicLinear, X, Y, XContainer, YContainer > {

    /* friend declarations */

    friend class SingleTableBase< LogLinearTable< X, Y, XContainer, YContainer >,
                                  interpolation::LogarithmicLinear, X, Y, XContainer, YContainer >;

    /* type aliases */

    using Parent = SingleTableBase< LogLinearTable< X, Y, XContainer, YContainer >,
                                    interpolation::LogarithmicLinear, X, Y, XContainer, YContainer >;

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

    LogLinearTable( const LogLinearTable& ) = default;
    LogLinearTable( LogLinearTable&& ) = default;

    LogLinearTable& operator=( const LogLinearTable& ) = default;
    LogLinearTable& operator=( LogLinearTable&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param y        the y values of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LogLinearTable( XContainer x, YContainer y, bool verify = true ) :
      Parent( std::move( x ), std::move( y ), verify ) {}

    /* methods */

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
