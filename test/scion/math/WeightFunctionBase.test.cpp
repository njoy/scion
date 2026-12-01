// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/WeightFunctionBase.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

// convenience typedefs
using namespace njoy::scion;
template < typename Derived, typename X >
using WeightFunctionBase = math::WeightFunctionBase< Derived, double, double >;
using HistogramPanel = interpolation::Panel< interpolation::Histogram, double, double >;
using LinLinPanel = interpolation::Panel< interpolation::LinearLinear, double, double >;
using LinLogPanel = interpolation::Panel< interpolation::LinearLogarithmic, double, double >;
using LogLinPanel = interpolation::Panel< interpolation::LogarithmicLinear, double, double >;
using LogLogPanel = interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >;
using CoulombPanel = interpolation::Panel< interpolation::CoulombPenetrability, double, double >;

// test class using default numerical integration
class Mean : public math::WeightFunctionBase< Mean, double, double > {

  friend class math::WeightFunctionBase< Mean, double, double >;
  using Parent = math::WeightFunctionBase< Mean, double, double >;

protected:

  double evaluate( double x ) const {

    return x;
  }

public:

  Mean() : Parent() {};
};

// test class for verifying which calculateIntegral() overload gets selected
class Sentinel : public math::WeightFunctionBase< Sentinel, double, double > {

  friend class math::WeightFunctionBase< Sentinel, double, double >;
  using Parent = math::WeightFunctionBase< Sentinel, double, double >;

protected:

  double evaluate( double ) const {

    return 1.;
  }

  // this line is required to avoid shadowing the function with the specialisations
  using Parent::calculateIntegral;

  double calculateIntegral( const double&, const double&, const HistogramPanel& ) const {

    return 1000.;
  }

  double calculateIntegral( const double&, const double&, const LinLinPanel& ) const {

    return 2000.;
  }

  double calculateIntegral( const double&, const double&, const LogLinPanel& panel ) const {

    return 3000. + panel.yLeft() + panel.yRight();
  }

  double calculateIntegral( const double&, const double&, const LogLogPanel& panel ) const {

    return 4000. + panel.yLeft() + panel.yRight();
  }

  double calculateIntegral( const double&, const double&, const CoulombPanel& ) const {

    return 5000.;
  }

public:

  Sentinel() : Parent() {};
};

SCENARIO( "WeightFunctionBase" ) {

  // note: test copied from MeanWeightFunction

  GIVEN( "a minimal mean weight function derived from it" ) {

    WHEN( "the data is given explicitly" ) {

      Mean weight;

      THEN( "the weight function can be constructed and members can be tested" ) {

        CHECK_THAT( 1e-8, WithinRel( weight.tolerance() ) );
      } // THEN

      THEN( "the weight function can be evaluated" ) {

        CHECK_THAT( 1., WithinRel( weight( 1. ) ) );
        CHECK_THAT( 3., WithinRel( weight( 3. ) ) );
        CHECK_THAT( 5., WithinRel( weight( 5. ) ) );
      } // THEN

      THEN( "the integral of the weight function over a panel can be calculated" ) {

        CHECK_THAT(  6., WithinRel( weight.integral( 2., 4. ) ) );
        CHECK_THAT( 12., WithinRel( weight.integral( 1., 5. ) ) );
      } // THEN

      THEN( "integration with histogram interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 1.5, WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0. , WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 0.75, WithinRel( weight.integral( 1.25, 1.75, HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.  , WithinRel( weight.integral( 1.25, 1.25, HistogramPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 0.625, WithinRel( weight.integral( 1. , 1.5, HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.875, WithinRel( weight.integral( 1.5, 2. , HistogramPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-lin interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 4., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 61. / 32., WithinRel( weight.integral( 1.25, 1.75, LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.       , WithinRel( weight.integral( 1.25, 1.25, LinLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT(  9. / 8., WithinRel( weight.integral( 1. , 1.5, LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 23. / 8., WithinRel( weight.integral( 1.5, 2. , LinLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-log interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x ( 1 + 3 / ln(2) * ln(x) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 4.2539361579999, WithinRel( weight.integral( 1., 2., LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.             , WithinRel( weight.integral( 1., 1., LinLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2.0812357798098, WithinRel( weight.integral( 1.25, 1.75, LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.             , WithinRel( weight.integral( 1.25, 1.25, LinLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 1.24672183910050, WithinRel( weight.integral( 1. , 1.5, LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 3.00721431889933, WithinRel( weight.integral( 1.5, 2. , LinLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-lin interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x exp( ln(4) (x-1) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 3.48840590735717, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.              , WithinRel( weight.integral( 1., 1., LogLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 1.55943869453258, WithinRel( weight.integral( 1.25, 1.75, LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.              , WithinRel( weight.integral( 1.25, 1.25, LogLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 0.92235279563756, WithinRel( weight.integral( 1. , 1.5, LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2.56605311171960, WithinRel( weight.integral( 1.5, 2. , LogLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-log interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x exp( ln(4)/ln(2) ln(x) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 3.75, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.  , WithinRel( weight.integral( 1., 1., LogLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 111. / 64., WithinRel( weight.integral( 1.25, 1.75, LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.        , WithinRel( weight.integral( 1.25, 1.25, LogLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 1.015625, WithinRel( weight.integral( 1. , 1.5, LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2.734375, WithinRel( weight.integral( 1.5, 2. , LogLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with coulomb interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 563.4270027081915, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 0.               , WithinRel( weight.integral( 2., 2., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 336.5567397603187, WithinRel( weight.integral( 3., 6., CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 0.               , WithinRel( weight.integral( 3., 3., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 159.2566055111112, WithinRel( weight.integral( 2. , 4.5, CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 404.1703971970700, WithinRel( weight.integral( 4.5, 7. , CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
      } // THEN

      THEN( "integration with multiple panels can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 11.75, WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.   , WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );

        CHECK_THAT(  49. / 3., WithinRel( weight.integral( 1.5, 2.5, HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 0., 4., 0., 8. ) ) ) );
        CHECK_THAT(  49. / 3., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 0., 4., 0., 8. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
        CHECK_THAT( 155. / 6., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 155. / 6., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 1., 3., 1., 5. ), LinLinPanel( 0., 4., 0., 8. ) ) ) );

        CHECK_THAT( 31. / 3., WithinRel( weight.integral( 1., 2., LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 0.      , WithinRel( weight.integral( 1., 1., LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 19. / 3., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 19. / 3., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 3., 1., 5. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
        CHECK_THAT( 0.      , WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 0.      , WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 3., 1., 5. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
      } // THEN

      THEN( "overrides with 2 panels work as intended" ) {

        // histogram simplification
        CHECK_THAT( 4., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 4., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 4., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 563.4270027081915, WithinRel( weight.integral( 2., 7., HistogramPanel( 2., 7., 1., 4. ), CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 563.4270027081915, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ), HistogramPanel( 2., 7., 1., 4. ) ), 1e-12 ) );
        CHECK_THAT( 563.4270027081915, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );

        // log-lin simplification
        CHECK_THAT( 9.229603147196709, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ), LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 9.229603147196709, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 16. ) ) ) );

        // log-log simplification
        CHECK_THAT( 10.5, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 10.5, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 16. ) ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a weight function with marker values for the single panel integrals" ) {

    WHEN( "integrating two panels" ) {

      // note: this weight function is designed to test the folding implementation
      //       mathematially speaking, the results make absolutely no sense

      Sentinel weight;

      THEN( "a histogram panel is reduced to a constant, regardless of the panel order" ) {

        // 2 * marker of the other panel
        CHECK_THAT(  2000., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 2., 5. ), HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT(  4000., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 2., 5. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT(  4000., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), HistogramPanel( 1., 2., 2., 5. ) ) ) );
        CHECK_THAT(  6010., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 2., 5. ), LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT(  6010., WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ), HistogramPanel( 1., 2., 2., 5. ) ) ) );
        CHECK_THAT(  8010., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 2., 5. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT(  8010., WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), HistogramPanel( 1., 2., 2., 5. ) ) ) );
        CHECK_THAT( 10000., WithinRel( weight.integral( 2., 7., HistogramPanel( 2., 7., 2., 5. ), CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
        CHECK_THAT( 10000., WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ), HistogramPanel( 2., 7., 2., 5. ) ) ) );
      } // THEN

      THEN( "two log-lin or two log-log panels are folded into a single panel" ) {

        // integral limits are equal to panel limits

        // marker + left and right values of the folded panel: 1 * 2 and 4 * 3
        CHECK_THAT( 3014., WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ), LogLinPanel( 1., 2., 2., 3. ) ) ) );
        CHECK_THAT( 3014., WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 2., 3. ), LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 4014., WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), LogLogPanel( 1., 2., 2., 3. ) ) ) );
        CHECK_THAT( 4014., WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 2., 3. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits

        // f(x) = 3^x and g(x) = 2^x integrated between 1 and 2
        // folded end values f(1) g(1) = 3 * 2 and f(2) g(2) = 9 * 4
        CHECK_THAT( 3042., WithinRel( weight.integral( 1., 2., LogLinPanel( 0., 3., 1., 27. ), LogLinPanel( 1., 4., 2., 16. ) ) ) );
        CHECK_THAT( 3042., WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 4., 2., 16. ), LogLinPanel( 0., 3., 1., 27. ) ) ) );

        // f(x) = x^2 and g(x) = 2x integrated between 1 and 2
        // folded end values 1 * 2 and 4 * 4
        CHECK_THAT( 4018., WithinRel( weight.integral( 1., 2., LogLogPanel( 0.5, 4., 0.25, 16. ), LogLogPanel( 0.5, 4., 1., 8. ) ) ) );
        CHECK_THAT( 4018., WithinRel( weight.integral( 1., 2., LogLogPanel( 0.5, 4., 1., 8. ), LogLogPanel( 0.5, 4., 0.25, 16. ) ) ) );

        // integral limits are between panel limits or for panels with overlapping domains

        // f(x) = 3^x and g(x) = 2^x integrated between 1.5 and 2.5
        // folded end values f(1.5) g(1.5) = 6^1.5 and f(2.5) g(2.5) = 6^2.5
        double marker = 3000. + std::pow( 6., 1.5 ) + std::pow( 6., 2.5 );
        CHECK_THAT( marker, WithinRel( weight.integral( 1.5, 2.5, LogLinPanel( 0., 3., 1., 27. ), LogLinPanel( 1., 4., 2., 16. ) ), 1e-12 ) );
        CHECK_THAT( marker, WithinRel( weight.integral( 1.5, 2.5, LogLinPanel( 1., 4., 2., 16. ), LogLinPanel( 0., 3., 1., 27. ) ), 1e-12 ) );

        // f(x) = x^2 and g(x) = 2x integrated between 1.5 and 2.5
        // folded end values 2.25 * 3 = 6.75 and 6.25 * 5 = 31.25
        CHECK_THAT( 4038., WithinRel( weight.integral( 1.5, 2.5, LogLogPanel( 0.5, 4., 0.25, 16. ), LogLogPanel( 0.5, 4., 1., 8. ) ), 1e-12 ) );
        CHECK_THAT( 4038., WithinRel( weight.integral( 1.5, 2.5, LogLogPanel( 0.5, 4., 1., 8. ), LogLogPanel( 0.5, 4., 0.25, 16. ) ), 1e-12 ) );
      }

      THEN( "other combinations use the numerical integration, regardless of the panel order" ) {

        // w(x) = 1, f(x) = x^2 and g(x) = 3x - 2 on [1,2]: integral of 3x^3 - 2x^2 = 79/12
        CHECK_THAT( 79. / 12., WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 79. / 12., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
