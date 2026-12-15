#ifndef NJOY_SCION_LINEARISATION_LINEARISER
#define NJOY_SCION_LINEARISATION_LINEARISER

// system includes
#include <cassert>
#include <algorithm>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

// other includes
#include "tools/std20/iterator.hpp"
#include "tools/std20/ranges.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/verification/ranges.hpp"

namespace njoy {
namespace scion {
namespace linearisation {

  /**
   *  @class
   *  @brief A generic linearisation object
   *
   *  The Lineariser uses an initial grid to subdivide the function domain into
   *  a number of panels. It is the responsibility of the user to provide an
   *  adequate first guess of this initial grid so that the function to be
   *  linearised is either always above or below the linear interpolation over
   *  the panel. A good first guess for this initial grid would be the minima,
   *  maxima and inflection points of the function (i.e. the roots of the first
   *  and second derivative of the function). The initial grid must be sorted
   *  and must not contain duplicate values.
   *
   *  During the linearisation process, a panel is subdivided into a new left
   *  and right panel using the user-provided split functor (e.g. the
   *  MidpointSplit functor that simply splits the panel in the middle). The
   *  convergence functor is then used to verify whether or not the original
   *  panel has converged (e.g. the ToleranceConvergence functor that verifies
   *  if the function value is within a given tolerance of the interpolated
   *  value at a point). If not, linearisation continues with the left panel
   *  and the right panel is stored for later use.
   *
   *  The Lineariser uses a generic convergence test and split function. The
   *  ConvergenceBase and SplitBase classes respectively provide the interface
   *  to be implemented by functor objects to be compatible with the Lineariser.
   *
   *  To protect against runaway splitting (e.g. at a discontinuity where the
   *  convergence can never be satisfied), the Lineariser checks a resolution
   *  limit:
   *
   *    xRight - xLeft <= resolution * scale
   *
   *  The default resolution is 100 times the machine epsilon. For a panel that
   *  does not contain zero, the scale is the largest of abs( xLeft ) and
   *  abs( xRight ). For a panel that contains zero (xLeft <= 0 <= xRight), the
   *  scale is the width of the panel. On a panel that contains zero, the function
   *  cannot be resolved below resolution times the width of the initial panel
   *  (if a smaller resolution is required, additional points near zero should be
   *  added to the initial grid).
   *
   *  The number of panels accepted by the resolution check is counted for
   *  diagnostic purposes. A well-behaved function should have zero unresolved 
      panels.
   */
  template < typename XContainer, typename YContainer = XContainer >
  class Lineariser {

    /* type aliases */

    using X = typename std::decay< typename XContainer::value_type >::type;
    using Y = typename std::decay< typename YContainer::value_type >::type;
    using T = decltype( std::declval< X >() / std::declval< X >() );

    /* fields */

    std::reference_wrapper< XContainer > x_;
    std::reference_wrapper< YContainer > y_;
    std::vector< X > xbuffer_;
    std::vector< Y > ybuffer_;

    T resolution_;
    std::size_t unresolved_;

    /* auxiliary functions */

    template< typename Functor, typename Convergence, typename Split >
    void panel( X xLeft, X xRight, Y yLeft, Y yRight,
            	  Functor&& functor, Convergence&& criterion, Split&& split ) {

      const X width = xRight - xLeft;

      while ( true ) {

        bool accept = false;
        const X scale = ( xLeft <= X( 0 ) ) && ( X( 0 ) <= xRight )
                        ? width
                        : std::max( std::abs( xLeft ), std::abs( xRight ) );

        if ( xRight - xLeft <= this->resolution() * scale ) {

          accept = true;
          ++this->unresolved_;
        }
        else {

          const X point = split( xLeft, xRight, yLeft, yRight );
          const Y trial = interpolation::linlin( point, xLeft, xRight, yLeft, yRight );
          const Y reference = functor( point );

          if ( criterion( trial, reference, xLeft, xRight, yLeft, yRight ) ) {

            accept = true;
          }
          else {

            this->xbuffer_.push_back( xRight );
            this->ybuffer_.push_back( yRight );
            xRight = point;
            yRight = reference;
          }
        }

        if ( accept ) {

          this->x_.get().push_back( xLeft );
          this->y_.get().push_back( yLeft );
          if ( ! this->xbuffer_.size() ) {

            break;
          }

          xLeft = xRight;
          yLeft = yRight;
          xRight = this->xbuffer_.back();
          yRight = this->ybuffer_.back();
          this->xbuffer_.pop_back();
          this->ybuffer_.pop_back();
        }
      }
    }

  public:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param x            a reference to the container where the x values are to be stored
     *  @param y            a reference to the container where the y values are to be stored
     *  @param resolution   the relative resolution limit (default is 100 times the machine epsilon)
     */
    Lineariser( XContainer& x, YContainer& y,
                const T& resolution = T( 100 ) * std::numeric_limits< T >::epsilon() ) :
      x_( x ), y_( y ), xbuffer_(), ybuffer_(),
      resolution_( resolution ), unresolved_( 0 ) {}

    /* methods */

    /**
     *  @brief Return the relative resolution limit
     */
    const T& resolution() const noexcept {

      return this->resolution_;
    }

    /**
     *  @brief Return the number of accepted panels through the resolution limit
     */
    std::size_t numberUnresolvedPanels() const noexcept {

      return this->unresolved_;
    }

    /**
     *  @brief Linearise a function
     *
     *  @param[in] xFirst        the iterator to the beginning of the initial x values
     *  @param[in] xLast         the iterator to the end of the initial x values
     *  @param[in] yFirst        the iterator to the beginning of the initial y values
     *  @param[in] functor       the function to linearise
     *  @param[in] convergence   the convergence criterion functor
     *  @param[in] split         the panel splitting functor
     */
    template< typename XIter, typename YIter,
              typename Functor, typename Convergence, typename Split,
              typename std::enable_if_t< tools::std20::forward_iterator< XIter > &&
                                         tools::std20::forward_iterator< YIter >, bool > = true >
    void operator()( XIter xFirst, XIter xLast, YIter yFirst, Functor&& functor,
                     Convergence&& convergence, Split&& split ) {

      assert( verification::isAtLeastOfSize( xFirst, xLast, 2 ) );
      assert( verification::isSorted( xFirst, xLast ) );
      assert( verification::isUnique( xFirst, xLast ) );

      this->unresolved_ = 0;

      X xLeft = *xFirst;
      Y yLeft = *yFirst;
      ++xFirst;
      ++yFirst;

      X xRight = xLeft;
      Y yRight = yLeft;

      while ( xFirst != xLast ) {

        xRight = *xFirst;
        yRight = *yFirst;
        ++xFirst;
        ++yFirst;

        this->panel( xLeft, xRight, yLeft, yRight,
                     std::forward< Functor >( functor ),
                     std::forward< Convergence >( convergence ),
                     std::forward< Split >( split ) );

        xLeft = xRight;
        yLeft = yRight;
      }

      if ( this->x_.get().size() ) {

        this->x_.get().push_back( xRight );
        this->y_.get().push_back( yRight );
      }
    }

    /**
     *  @brief Linearise a function
     *
     *  @param[in] xFirst        the iterator to the beginning of the initial x values
     *  @param[in] xLast         the iterator to the end of the initial x values
     *  @param[in] functor       the function to linearise
     *  @param[in] convergence   the convergence criterion functor
     *  @param[in] split         the panel splitting functor
     */
    template< typename XIter, typename Functor, typename Convergence, typename Split,
              typename std::enable_if_t< tools::std20::forward_iterator< XIter >, bool > = true >
    void operator()( XIter xFirst, XIter xLast, Functor&& functor,
                     Convergence&& convergence, Split&& split ) {

      std::vector< Y > values( std::distance( xFirst, xLast ) );
      std::transform( xFirst, xLast, values.begin(), [&] ( const X& x ) { return functor( x ); } );

      ( *this )( xFirst, xLast, values.begin(),
                 std::forward< Functor >( functor ),
                 std::forward< Convergence >( convergence ),
                 std::forward< Split >( split ) );
    }

    /**
     *  @brief Linearise a function
     *
     *  @param[in] x             the initial x grid
     *  @param[in] functor       the function to linearise
     *  @param[in] convergence   the convergence criterion functor
     *  @param[in] split         the panel splitting functor
     */
    template< typename XRange, typename Functor, typename Convergence, typename Split,
              typename std::enable_if_t< tools::std20::range< XRange >, bool > = true >
    void operator()( const XRange& x, Functor&& functor,
                     Convergence&& convergence, Split&& split ) {

      ( *this )( x.begin(), x.end(),
                 std::forward< Functor >( functor ),
                 std::forward< Convergence >( convergence ),
                 std::forward< Split >( split ) );
    }

    /**
     *  @brief Linearise a function
     *
     *  @param[in] x             the initial x grid
     *  @param[in] y             the initial y values
     *  @param[in] functor       the function to linearise
     *  @param[in] convergence   the convergence criterion functor
     *  @param[in] split         the panel splitting functor
     */
    template< typename XRange, typename YRange, typename Functor,
              typename Convergence, typename Split,
              typename std::enable_if_t< tools::std20::range< XRange > &&
                                         tools::std20::range< YRange >, bool > = true >
    void operator()( const XRange& x, const YRange& y, Functor&& functor,
                     Convergence&& convergence, Split&& split ) {

      assert( verification::isSameSize( x, y ) );

      ( *this )( x.begin(), x.end(), y.begin(),
                 std::forward< Functor >( functor ),
                 std::forward< Convergence >( convergence ),
                 std::forward< Split >( split ) );
    }
  };

} // linearisation namespace
} // scion namespace
} // njoy namespace

#endif
