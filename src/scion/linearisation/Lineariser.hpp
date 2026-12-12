#ifndef NJOY_SCION_LINEARISATION_LINEARISER
#define NJOY_SCION_LINEARISATION_LINEARISER

// system includes
#include <cassert>
#include <algorithm>
#include <functional>
#include <iterator>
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
   */
  template < typename XContainer, typename YContainer = XContainer >
  class Lineariser {

    /* type aliases */

    using X = typename std::decay< typename XContainer::value_type >::type;
    using Y = typename std::decay< typename YContainer::value_type >::type;

    /* fields */

    std::reference_wrapper< XContainer > x_;
    std::reference_wrapper< YContainer > y_;
    std::vector< X > xbuffer_;
    std::vector< Y > ybuffer_;

    /* auxiliary function */

    template< typename Functor, typename Convergence, typename Split >
    void panel( X xLeft, X xRight, Y yLeft, Y yRight,
            	  Functor&& functor, Convergence&& criterion, Split&& split ) {

      while ( true ) {

        const X point = split( xLeft, xRight, yLeft, yRight );
        const Y trial = interpolation::linlin( point, xLeft, xRight, yLeft, yRight );
        const Y reference = functor( point );

        if ( criterion( trial, reference, xLeft, xRight, yLeft, yRight ) ) {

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
        else {

          this->xbuffer_.push_back( xRight );
          this->ybuffer_.push_back( yRight );
          xRight = point;
          yRight = reference;
        }
      }
    }

  public:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param x   a reference to the container where the x values are to be stored
     *  @param y   a reference to the container where the y values are to be stored
     */
    Lineariser( XContainer& x, YContainer& y ) :
      x_( x ), y_( y ), xbuffer_(), ybuffer_() {}

    /* methods */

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
