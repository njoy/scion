#ifndef NJOY_SCION_MATH_HISTOGRAMTABLE
#define NJOY_SCION_MATH_HISTOGRAMTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/Histogram.hpp"
#include "scion/linearisation/ToleranceConvergence.hpp"
#include "scion/math/SingleTableBase.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Tabulated x,y data with histogram interpolation (y is constant in x)
   *
   *  The HistogramTable is templatised on the container type used for the
   *  x and y values in addition to the actual x and y types. This allows us to
   *  use something like utility::IteratorView instead of std::vector.
   */
  template < typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class HistogramTable :
    public SingleTableBase< HistogramTable< X, Y, XContainer, YContainer >,
                            interpolation::Histogram, X, Y, XContainer, YContainer > {

    /* friend declarations */

    friend class SingleTableBase< HistogramTable< X, Y, XContainer, YContainer >,
                                  interpolation::Histogram, X, Y, XContainer, YContainer >;

    /* type aliases */

    using Parent = SingleTableBase< HistogramTable< X, Y, XContainer, YContainer >,
                                    interpolation::Histogram, X, Y, XContainer, YContainer >;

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

    HistogramTable( const HistogramTable& ) = default;
    HistogramTable( HistogramTable&& ) = default;

    HistogramTable& operator=( const HistogramTable& ) = default;
    HistogramTable& operator=( HistogramTable&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param y        the y values of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    HistogramTable( XContainer x, YContainer y, bool verify = true ) :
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
     *  @param[in] convergence    the linearisation convergence criterion (default 0.1 %)
     */
    template < typename Convergence = linearisation::ToleranceConvergence< X, Y > >
    std::pair< std::vector< X >, std::vector< Y > >
    linearise( Convergence&& = Convergence() ) const {

      std::vector< X > x = { this->x().front() };
      std::vector< Y > y = { this->y().front() };
      for ( unsigned int i = 1; i < this->x().size(); ++i ) {

        x.push_back( this->x()[i] );
        x.push_back( this->x()[i] );
        y.push_back( this->y()[i-1] );
        y.push_back( this->y()[i] );
      }
      x.pop_back();
      y.pop_back();

      return std::make_pair( std::move( x ), std::move( y ) );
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
