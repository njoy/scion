#ifndef NJOY_SCION_MATH_SINGLETABLEBASE
#define NJOY_SCION_MATH_SINGLETABLEBASE

// system includes
#include <cassert>

// other includes
#include "tools/Log.hpp"
#include "scion/interpolation/InterpolationType.hpp"
#include "scion/interpolation/Panel.hpp"
#include "scion/linearisation/ToleranceConvergence.hpp"
#include "scion/linearisation/MidpointSplit.hpp"
#include "scion/linearisation/Lineariser.hpp"
#include "scion/integration/integral.hpp"
#include "scion/integration/cumulativeIntegral.hpp"
#include "scion/math/OneDimensionalFunctionBase.hpp"
#include "scion/verification/ranges.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Base class for x,y tabulated data using a single interpolation region
   *
   *  This base class provides the common interface for single region
   *  interpolation data such as the LinearLinearTable, LogLogTable, etc.
   */
  template < typename Derived, typename Interpolator,
             typename X, typename Y,
             typename XContainer = std::vector< X >,
             typename YContainer = std::vector< Y > >
  class SingleTableBase : public OneDimensionalFunctionBase< Derived, X, Y > {

    /* friend declarations */

    friend class OneDimensionalFunctionBase< Derived, X, Y >;

    /* type aliases */

    using Parent = OneDimensionalFunctionBase< Derived, X, Y >;

    /* fields */

    XContainer x_;
    YContainer y_;

    /* auxiliary function */

    static void verifyTable( const XContainer& x, const YContainer& y ) {

      if ( ( ! verification::isAtLeastOfSize( x, 2 ) ) ||
           ( ! verification::isAtLeastOfSize( y, 2 ) ) ) {

        Log::error( "Insufficient x or y values defined for x,y tabulated data "
                    "with a single interpolation type (at least 2 points are "
                    "required)" );
        Log::info( "x.size(): {}", x.size() );
        Log::info( "y.size(): {}", y.size() );
        throw std::exception();
      }

      if ( ! verification::isSameSize( x, y ) ) {

        Log::error( "Inconsistent number of x and y values for x,y tabulated data "
                    "with a single interpolation type" );
        Log::info( "x.size(): {}", x.size() );
        Log::info( "y.size(): {}", y.size() );
        throw std::exception();
      }

      if ( ! verification::isSorted( x ) ) {

        Log::error( "The x values do not appear to be in ascending order for "
                    "x,y tabulated data with a single interpolation type" );
        throw std::exception();
      }

      if ( ! verification::isUnique( x ) ) {

        Log::error( "The x values do not appear to be unique for x,y tabulated values "
                    "with a single interpolation type" );

        auto iter = std::adjacent_find( x.begin(), x.end() );
        while ( iter != x.end() ) {

          Log::info( "Duplicate x value found: {}", *iter );
          iter = std::adjacent_find( ++iter, x.end() );
        }
        throw std::exception();
      }
    }

    /* interface implementation functions */

    /**
     *  @brief Return the lower limit of the domain
     */
    decltype(auto) lower() const noexcept {

      return this->x().front();
    }

    /**
     *  @brief Return the upper limit of the domain
     */
    decltype(auto) upper() const noexcept {

      return this->x().back();
    }

  protected:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param x        the x values of the tabulated data
     *  @param y        the y values of the tabulated data
     *  @param verify   flag to indicate whether or not to perform verification tests (default true)
     */
    SingleTableBase( XContainer x, YContainer y, bool verify = true ) :
      x_( std::move( x ) ), y_( std::move( y ) ) {

      if ( verify ) {

        verifyTable( this->x(), this->y() );
      }
    }

    SingleTableBase( const SingleTableBase& ) = default;
    SingleTableBase( SingleTableBase&& ) = default;

    SingleTableBase& operator=( const SingleTableBase& ) = default;
    SingleTableBase& operator=( SingleTableBase&& ) = default;

    /* methods */

    /**
     *  @brief Interpolate
     *
     *  @param[in] x        the value of x
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    static constexpr Y interpolate( const X& x,
                                    const X& xLeft, const X& xRight,
                                    const Y& yLeft, const Y& yRight ) noexcept {

      return Interpolator{}( x, xLeft, xRight, yLeft, yRight );
    }

    /**
     *  @brief Create an interpolation panel
     *
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    static constexpr interpolation::Panel< Interpolator, X, Y >
    makePanel( const X& xLeft, const X& xRight,
               const Y& yLeft, const Y& yRight ) noexcept {

      return interpolation::Panel< Interpolator, X, Y >( xLeft, xRight, yLeft, yRight );
    }

  public:

    /* type aliases */

    using InterpolatorType = Interpolator;
    using PanelType = interpolation::Panel< InterpolatorType, X, Y >;
    using typename Parent::XType;
    using typename Parent::YType;

    /* methods */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr interpolation::InterpolationType interpolation() noexcept {

      return Interpolator::type();
    }

    /**
     *  @brief Return the x values of the table
     */
    const XContainer& x() const noexcept {

      return this->x_;
    }

    /**
     *  @brief Return the y values of the table
     */
    const YContainer& y() const noexcept {

      return this->y_;
    }

    /**
     *  @brief Return the number of points in the table
     */
    std::size_t numberPoints() const noexcept {

      return this->x().size();
    }

    /**
     *  @brief Return the number of panels in the table
     */
    std::size_t numberPanels() const noexcept {

      return this->numberPoints() - 1;
    }

    /**
     *  @brief Evaluate the function for a value of x
     *
     *  @param x   the value to be evaluated
     */
    Y evaluate( const X& x ) const {

      auto xIter = std::next( this->x().begin() );
      if ( x != *this->x().begin() ) {

        xIter = std::lower_bound( this->x().begin(), this->x().end(), x );
      }

      if ( this->x().end() == xIter ) {

        return Y( 0. );
      }
      else if ( this->x().begin() == xIter ) {

        return Y( 0. );
      }
      else {

        auto yIter = this->y().begin();
        std::advance( yIter, std::distance( this->x().begin(), xIter ) );

        return static_cast< const Derived* >( this )->interpolate( x, *std::prev( xIter ), *xIter,
                                                                   *std::prev( yIter ), *yIter );
      }
    }

    /**
     *  @brief Return the panel with the requested index
     *
     *  @param[in] i   the index of the panel
     */
    PanelType panel( std::size_t i ) const {

      assert( i < this->numberPanels() );

      return static_cast< const Derived* >( this )->makePanel(
                 this->x()[i], this->x()[i+1],
                 this->y()[i], this->y()[i+1] );
    }

    /**
     *  @brief Linearise the table and return the linearised x and y data
     *
     *  @param[in] convergence    the linearisation convergence criterion (default 0.1 %)
     */
    template < typename Convergence = linearisation::ToleranceConvergence< X, Y > >
    std::pair< std::vector< X >, std::vector< Y > >
    linearise( Convergence&& convergence = Convergence() ) const {

      std::vector< X > x;
      std::vector< Y > y;
      linearisation::Lineariser lineariser( x, y );
      lineariser( this->x(),
                  this->y(),
                  *this,
                  std::forward< Convergence >( convergence ),
                  linearisation::MidpointSplit< X, Y >() );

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

        return weight.integral( xLeft, xRight, static_cast< const Derived* >( this )->makePanel( xLeft, xRight, yLeft, yRight ) );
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

        return weight.integral( xLeft, xRight, static_cast< const Derived* >( this )->makePanel( xLeft, xRight, yLeft, yRight ) );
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

        return static_cast< const Derived* >( this )->interpolate( x, xLeft, xRight, yLeft, yRight );
      };
      auto integrator = [&] ( const X& xLeft, const X& xRight,
                              const Y& yLeft, const Y& yRight ) -> decltype(auto) {

        return weight.integral( xLeft, xRight, static_cast< const Derived* >( this )->makePanel( xLeft, xRight, yLeft, yRight ) );
      };
      integration::integral( this->x(), this->y(), boundaries, integrals,
                             interpolator, integrator );
    }
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
