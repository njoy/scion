#ifndef NJOY_SCION_MATH_LOGLOGTABLE
#define NJOY_SCION_MATH_LOGLOGTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/math/SingleTableBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,y data with log-log interpolation (ln(y) is linear in ln(x))
   *
   *  The LogLogTable is templatised on the container type used for the
   *  x and y values in addition to the actual x and y types. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class LogLogTable :
    public SingleTableBase< LogLogTable< X, Y, XContainer, YContainer >,
                            interpolation::LogarithmicLogarithmic, X, Y, XContainer, YContainer > {

    /* friend declarations */

    friend class SingleTableBase< LogLogTable< X, Y, XContainer, YContainer >,
                                  interpolation::LogarithmicLogarithmic, X, Y, XContainer, YContainer >;

    /* type aliases */

    using Parent = SingleTableBase< LogLogTable< X, Y, XContainer, YContainer >,
                                    interpolation::LogarithmicLogarithmic, X, Y, XContainer, YContainer >;

    /* fields */

    /* auxiliary functions */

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

    LogLogTable( const LogLogTable& ) = default;
    LogLogTable( LogLogTable&& ) = default;

    LogLogTable& operator=( const LogLogTable& ) = default;
    LogLogTable& operator=( LogLogTable&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param y        the y values of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    LogLogTable( XContainer x, YContainer y, bool verify = true ) :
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
