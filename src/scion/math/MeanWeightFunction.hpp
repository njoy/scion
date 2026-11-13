#ifndef NJOY_SCION_MATH_MEANWEIGHTFUNCTION
#define NJOY_SCION_MATH_MEANWEIGHTFUNCTION

// system includes

// other includes
#include "scion/math/WeightFunctionBase.hpp"
#include "scion/integration.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief A weight function w(x) = x
   *
   *  Numerical integration using adaptive Gauss-Lobatto is used for panels
   *  with Coulomb penetrability interpolation. Because we use adaptive Gauss-Lobatto,
   *  the relative tolerance given (default of 1e-8) is the targeted relative tolerance.
   *  In practice the real error can be far smaller.
   */
  template < typename X, typename T = decltype( std::declval< X >() / std::declval< X >() ) >
  class MeanWeightFunction : public WeightFunctionBase< MeanWeightFunction< X, T >, X, X, T > {

    /* friend declarations */

    friend class WeightFunctionBase< MeanWeightFunction< X, T >, X, X, T >;

    /* type aliases */

    using Parent = WeightFunctionBase< MeanWeightFunction< X, T >, X, X, T >;

    /* interface implementation functions */

    /**
     *  @brief Evaluate the weight function
     */
    X evaluate( const X& x ) const noexcept {

      return x;
    }

    // this line is required to avoid shadowing the function with the specialisations
    using Parent::calculateIntegral;

    /**
     *  @brief Calculate the integral of the weight function over a panel
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     */
    template < typename I = decltype( std::declval< X >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight ) const {

      return integration::linlin( xLeft, xRight, xLeft, xRight );
    }

    /**
     *  @brief Integrate w(x) * f(x) over a panel using histogram interpolation
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     *  @param yLeft    the tabulated function value at the left boundary of the panel
     *  @param yRight   the tabulated function value at the right boundary of the panel
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::Histogram, X, Y >& panel ) const {

      return integration::histogramMean( xLeft, xRight, panel.left(), panel.right() );
    }

    /**
     *  @brief Integrate w(x) * f(x) over a panel using lin-lin interpolation
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     *  @param yLeft    the tabulated function value at the left boundary of the panel
     *  @param yRight   the tabulated function value at the right boundary of the panel
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::LinearLinear, X, Y >& panel ) const {

      return integration::linLinMean( xLeft, xRight, panel.left(), panel.right() );
    }

    /**
     *  @brief Integrate w(x) * f(x) over a panel using lin-log interpolation
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     *  @param yLeft    the tabulated function value at the left boundary of the panel
     *  @param yRight   the tabulated function value at the right boundary of the panel
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::LinearLogarithmic, X, Y >& panel ) const {

      return integration::linLogMean( xLeft, xRight, panel.left(), panel.right() );
    }

    /**
     *  @brief Integrate w(x) * f(x) over a panel using log-lin interpolation
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     *  @param yLeft    the tabulated function value at the left boundary of the panel
     *  @param yRight   the tabulated function value at the right boundary of the panel
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::LogarithmicLinear, X, Y >& panel ) const {

      return integration::logLinMean( xLeft, xRight, panel.left(), panel.right() );
    }

    /**
     *  @brief Integrate w(x) * f(x) over a panel using log-log interpolation
     *
     *  @param xLeft    the left boundary of the panel
     *  @param xRight   the right boundary of the panel
     *  @param yLeft    the left y-value of the tabulated function
     *  @param yRight   the right y-value of the tabulated function
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::LogarithmicLogarithmic, X, Y >& panel ) const {

      return integration::logLogMean( xLeft, xRight, panel.left(), panel.right() );
    }

    /**
     *  @brief Integrate w(x) * x * f(x) over a panel using Coulomb Penetrability interpolation
     *
     *  @param xLeft       the left boundary of the panel
     *  @param xRight      the right boundary of the panel
     *  @param yLeft       the left y-value of the tabulated function
     *  @param yRight      the right y-value of the tabulated function
     *  @param threshold   the reaction threshold
     */
    template < typename Y, typename I = decltype( std::declval< X >() * std::declval< Y >() * std::declval< X >() ) >
    I calculateIntegral( const X& xLeft, const X& xRight,
                         const interpolation::Panel< interpolation::CoulombPenetrability, X, Y >& panel ) const {

      return integration::coulombMean( xLeft, xRight, panel.left(), panel.right(), panel.threshold(),
                                       this->tolerance() );
    }

  public:

    /* type aliases */

    using typename Parent::XType;
    using typename Parent::YType;

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param tolerance   the targeted numerical integration tolerance (default 1e-8)
     */
    MeanWeightFunction( T tolerance = T( 1e-8 ) ) :
      Parent( std::move( tolerance ) ) {}

    /* methods */

    using Parent::tolerance;
    using Parent::operator();
    using Parent::integral;
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
