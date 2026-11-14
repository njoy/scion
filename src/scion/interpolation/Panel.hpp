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

    Y left_;
    Y right_;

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
     *  @param[in] yLeft    the left value on the y interval
     *  @param[in] yRight   the right value on the y interval
     */
    constexpr Panel( Y yLeft, Y yRight ) :
      left_( std::move( yLeft ) ), right_( std::move( yRight ) ) {}

    /* methods */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType type() noexcept {

      return Interpolator::type();
    }

    /**
     *  @brief Return the left value on the y interval
     */
    const Y& left() const noexcept {

      return this->left_;
    }

    /**
     *  @brief Return the right value on the y interval
     */
    const Y& right() const noexcept {

      return this->right_;
    }

    /**
     *  @brief Perform interpolation over the panel
     *
     *  @param[in] x        the value of x
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     */
    Y operator()( const X& x, const X& xLeft, const X& xRight ) const noexcept {

      return Interpolator{}( x, xLeft, xRight, this->left(), this->right() );
    }

    /**
     *  @brief Create a subpanel
     *
     *  @param[in] a        the left value on the x subinterval (xLeft <= a)
     *  @param[in] b        the right value on the x subinterval (b <= xRight)
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     */
    Panel subpanel( const X& a, const X& b, const X& xLeft, const X& xRight ) const noexcept {

      return Panel( a == xLeft ? this->left() : this->operator()( a, xLeft, xRight ),
                    b == xRight ? this->right() : this->operator()( b, xLeft, xRight ) );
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

    Y left_;
    Y right_;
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
     *  @param[in] yLeft       the left value on the y interval
     *  @param[in] yRight      the right value on the y interval
     *  @param[in] threshold   the threshold value (threshold < xLeft)
     */
    constexpr Panel( Y yLeft, Y yRight, X threshold ) :
      left_( std::move( yLeft ) ), right_( std::move( yRight ) ),
      threshold_( std::move( threshold ) ) {}

    /* methods */

    /**
     *  @brief Return the interpolation type
     */
    static constexpr InterpolationType type() noexcept {

      return CoulombPenetrability::type();
    }

    /**
     *  @brief Return the left value on the y interval
     */
    const Y& left() const noexcept {

      return this->left_;
    }

    /**
     *  @brief Return the right value on the y interval
     */
    const Y& right() const noexcept {

      return this->right_;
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
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     */
    Y operator()( const X& x, const X& xLeft, const X& xRight ) const noexcept {

      return CoulombPenetrability{}( x, xLeft, xRight, this->left(), this->right(), this->threshold() );
    }

    /**
     *  @brief Create a subpanel
     *
     *  @param[in] a        the left value on the x subinterval (xLeft <= a)
     *  @param[in] b        the right value on the x subinterval (b <= xRight)
     *  @param[in] xLeft    the left value on the x interval
     *  @param[in] xRight   the right value on the x interval
     */
    Panel subpanel( const X& a, const X& b, const X& xLeft, const X& xRight ) const noexcept {

      return Panel( a == xLeft ? this->left() : this->operator()( a, xLeft, xRight ),
                    b == xRight ? this->right() : this->operator()( b, xLeft, xRight ),
                    this->threshold() );
    }
  };

} // interpolation namespace
} // scion namespace
} // njoy namespace

#endif
