// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/MeanWeightFunction.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

// convenience typedefs
using namespace njoy::scion;
using MeanWeightFunction = math::MeanWeightFunction< double >;
using HistogramPanel = interpolation::Panel< interpolation::Histogram, double, double >;
using LinLinPanel = interpolation::Panel< interpolation::LinearLinear, double, double >;
using LinLogPanel = interpolation::Panel< interpolation::LinearLogarithmic, double, double >;
using LogLinPanel = interpolation::Panel< interpolation::LogarithmicLinear, double, double >;
using LogLogPanel = interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >;
using CoulombPanel = interpolation::Panel< interpolation::CoulombPenetrability, double, double >;

SCENARIO( "MeanWeightFunction" ) {

  GIVEN( "a constant weight function" ) {

    WHEN( "the data is given explicitly" ) {

      MeanWeightFunction weight;

      THEN( "a MeanWeightFunction can be constructed and members can be tested" ) {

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

      // test results taken from the mean integration tests

      THEN( "integration with histogram interpolation can be performed" ) {

        CHECK_THAT( 1.5, WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-lin interpolation can be performed" ) {

        CHECK_THAT( 4., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-log interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x ( 1 + 3 / ln(2) * ln(x) ) dx between 1 and 2"
        // it was verified using Gauss-Legendre 64 quadrature as well
        CHECK_THAT( 4.2539361579999, WithinRel( weight.integral( 1., 2., LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-lin interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x exp( ln(4) (x-1) ) dx between 1 and 2"
        // it was verified using Gauss-Legendre 64 quadrature as well
        CHECK_THAT( 3.48840590735717, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LogLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-log interpolation can be performed" ) {

        // this value was calculated using Wolfram Alpha using this command:
        // "integrate x exp( ln(4)/ln(2) ln(x) ) dx between 1 and 2"
        // it was verified using Gauss-Legendre 64 quadrature as well
        CHECK_THAT( 3.75, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LogLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with coulomb interpolation can be performed" ) {

        // test values taken from integration::coulombMean
        CHECK_THAT( 563.4270027081915, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 2., 2., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
      } // THEN

      THEN( "integration with multiple panels can be performed" ) {

        CHECK_THAT( 11.75, WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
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
} // SCENARIO
