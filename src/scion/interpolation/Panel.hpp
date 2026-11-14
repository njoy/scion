#ifndef NJOY_SCION_INTERPOLATION_PANEL
#define NJOY_SCION_INTERPOLATION_PANEL

// system includes
#include <utility>

// other includes
#include "scion/interpolation/InterpolationType.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

namespace njoy {
namespace scion {
namespace interpolation {

  /**
   *  @class
   *  @brief An interpolation helper class
   */
  template < typename Interpolator, typename X, typename Y >
  class Panel {

    /* fields */

    X xleft_;
    X xright_;
    Y yleft_;
    Y yright_;

  public:

    /* type aliases */

    using InterpolatorType = Interpolator;
    using XType = X;
    using YType = Y;

    /* constructors */

    constexpr Panel( const Panel& ) = default;
    constexpr Panel( Panel&& ) = default;

    constexpr Panel& operator=( const Panel& ) = default;
    constexpr Panel& operator=( Panel&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    constexpr Panel( X xLeft, X xRight, Y yLeft, Y yRight ) :
      xleft_( std::move( xLeft ) ), xright_( std::move( xRight ) ),
      yleft_( std::move( yLeft ) ), yright_( std::move( yRight ) ) {}

    /* methods */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType type() noexcept {

      return Interpolator::type();
    }

    /**
     *  @brief Return the left value on the x interval
     */
    const X& xLeft() const noexcept {

      return this->xleft_;
    }

    /**
     *  @brief Return the right value on the x interval
     */
    const X& xRight() const noexcept {

      return this->xright_;
    }

    /**
     *  @brief Return the left value on the y interval
     */
    const Y& yLeft() const noexcept {

      return this->yleft_;
    }

    /**
     *  @brief Return the right value on the y interval
     */
    const Y& yRight() const noexcept {

      return this->yright_;
    }

    /**
     *  @brief Perform interpolation over the panel
     *
     *  @param[in] x        the value of x
     */
    Y operator()( const X& x ) const noexcept {

      //! @todo move the boundary logic to the interpolators themselves
      //!       to fix the Gauss-Lobatto issue more cleanly

      if constexpr ( Panel::type() == InterpolationType::Histogram ) {

        // Gauss-Lobatto needs this to be constant (it samples the boundaries)
        return this->yLeft();
      }
      else {

        if ( x == this->xLeft() ) {

          return this->yLeft();
        }
        else if ( x == this->xRight() ) {

          return this->yRight();
        }
        else {

          return Interpolator{}( x, this->xLeft(), this->xRight(), this->yLeft(), this->yRight() );
        }
      }
    }
  };

  /**
   *  @class
   *  @brief A specialised Panel class for Coulomb penetrability
   *
   *  We require this specialisation to store the threshold in addition to the
   *  y values over the panel.
   */
  template < typename X, typename Y >
  class Panel< CoulombPenetrability, X, Y > {

    /* fields */

    X xleft_;
    X xright_;
    Y yleft_;
    Y yright_;
    X threshold_;

  public:

    /* type aliases */

    using InterpolatorType = CoulombPenetrability;
    using XType = X;
    using YType = Y;

    /* constructors */

    constexpr Panel( const Panel& ) = default;
    constexpr Panel( Panel&& ) = default;

    constexpr Panel& operator=( const Panel& ) = default;
    constexpr Panel& operator=( Panel&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param[in] xLeft       the left value on the x interval
     *  @param[in] xRight      the right value on the x interval
     *  @param[in] yLeft       the left value on the y interval
     *  @param[in] yRight      the right value on the y interval
     *  @param[in] threshold   the threshold value (threshold < xLeft)
     */
    constexpr Panel( X xLeft, X xRight, Y yLeft, Y yRight, X threshold ) :
      xleft_( std::move( xLeft ) ), xright_( std::move( xRight ) ),
      yleft_( std::move( yLeft ) ), yright_( std::move( yRight ) ),
      threshold_( std::move( threshold ) ) {}

    /* methods */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType type() noexcept {

      return CoulombPenetrability::type();
    }

    /**
     *  @brief Return the left value on the x interval
     */
    const X& xLeft() const noexcept {

      return this->xleft_;
    }

    /**
     *  @brief Return the right value on the x interval
     */
    const X& xRight() const noexcept {

      return this->xright_;
    }

    /**
     *  @brief Return the left value on the y interval
     */
    const Y& yLeft() const noexcept {

      return this->yleft_;
    }

    /**
     *  @brief Return the right value on the y interval
     */
    const Y& yRight() const noexcept {

      return this->yright_;
    }

    /**
     *  @brief Return the threshold value
     */
    const X& threshold() const noexcept {

      return this->threshold_;
    }

    /**
     *  @brief Perform interpolation over the panel
     *
     *  @param[in] x        the value of x
     */
    Y operator()( const X& x ) const noexcept {

      //! @todo move the boundary logic to the interpolators themselves

      if ( x == this->xLeft() ) {

        return this->yLeft();
      }
      else if ( x == this->xRight() ) {

        return this->yRight();
      }
      else {

        return CoulombPenetrability{}( x, this->xLeft(), this->xRight(), this->yLeft(), this->yRight(),
                                       this->threshold() );
      }
    }
  };

} // interpolation namespace
} // scion namespace
} // njoy namespace

#endif
