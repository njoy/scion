#ifndef NJOY_SCION_MATH_HISTOGRAMTABLE
#define NJOY_SCION_MATH_HISTOGRAMTABLE

// system includes
#include <vector>

// other includes
#include "scion/interpolation/InterpolationType.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/integration/integral.hpp"
#include "scion/integration/cumulativeIntegral.hpp"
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

  public:

    /* type aliases */

    using typename Parent::InterpolatorType;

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

    /**
     *  @brief Calculate the integral of w(x) * f(x) dx over the interpolation region
     *
     *  @param[in] weight   the weight function
     */
    template < typename WeightFunction >
    decltype(auto) integrate( const WeightFunction& weight ) const {

      auto integrator = [&] ( const X& xLeft, const X& xRight,
                              const Y& yLeft, const Y& yRight ) -> decltype(auto) {

        return weight.integrateHistogram( xLeft, xRight, yLeft, yRight );
      };
      return integration::integral( this->x(), this->y(), integrator );
    }

    /**
     *  @brief Calculate the cumulative integral of w(x) * f(x) dx over the interpolation region
     *
     *  @param[in] rbegin   the iterator to the cumulative integral for the first x value
     *  @param[in] weight   the weight function
     */
    template < typename RIterator, typename WeightFunction >
    void cumulativeIntegrate( RIterator rbegin, const WeightFunction& weight ) const {

      auto integrator = [&] ( const X& xLeft, const X& xRight,
                              const Y& yLeft, const Y& yRight ) -> decltype(auto) {

        return weight.integrateHistogram( xLeft, xRight, yLeft, yRight );
      };
      return integration::cumulativeIntegral( this->x(), this->y(), rbegin, integrator );
    }

    /**
     *  @brief Accumulate the integral of w(x) * f(x) dx over a set of groups
     *
     *  @param[in] weight       the weight function
     *  @param[in] boundaries   the range of boundary values
     *  @param[in] integrals    the range of integral values
     */
    template < typename WeightFunction, typename BRange, typename RRange >
    void integrate( const WeightFunction& weight,
                    const BRange& boundaries,
                    RRange& integrals ) const {

      auto interpolator = [this] ( const X& x, const X& xLeft, const X& xRight,
                                   const Y& yLeft, const Y& yRight ) {

        return this->interpolate( x, xLeft, xRight, yLeft, yRight );
      };
      auto integrator = [&] ( const X& xLeft, const X& xRight,
                              const Y& yLeft, const Y& yRight ) -> decltype(auto) {

        return weight.integrateHistogram( xLeft, xRight, yLeft, yRight );
      };
      integration::integral( this->x(), this->y(), boundaries, integrals,
                             interpolator, integrator );
    }
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
