// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/ConstantWeightFunction.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

// convenience typedefs
using namespace njoy::scion;
using ConstantWeightFunction = math::ConstantWeightFunction< double, double >;
using HistogramPanel = interpolation::Panel< interpolation::Histogram, double, double >;
using LinLinPanel = interpolation::Panel< interpolation::LinearLinear, double, double >;
using LinLogPanel = interpolation::Panel< interpolation::LinearLogarithmic, double, double >;
using LogLinPanel = interpolation::Panel< interpolation::LogarithmicLinear, double, double >;
using LogLogPanel = interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >;
using CoulombPanel = interpolation::Panel< interpolation::CoulombPenetrability, double, double >;

SCENARIO( "ConstantWeightFunction" ) {

  GIVEN( "a constant weight function" ) {

    WHEN( "the data is given explicitly" ) {

      double constant = 2.;

      ConstantWeightFunction weight( constant );

      THEN( "a ConstantWeightFunction can be constructed and members can be tested" ) {

        CHECK_THAT( 2., WithinRel( weight.constant() ) );
        CHECK_THAT( 1e-8, WithinRel( weight.tolerance() ) );
      } // THEN

      THEN( "the weight function can be evaluated" ) {

        CHECK_THAT( 2., WithinRel( weight( 1. ) ) );
        CHECK_THAT( 2., WithinRel( weight( 3. ) ) );
        CHECK_THAT( 2., WithinRel( weight( 5. ) ) );
      } // THEN

      THEN( "the integral of the weight function over a panel can be calculated" ) {

        CHECK_THAT( 4., WithinRel( weight.integral( 2., 4. ) ) );
        CHECK_THAT( 8., WithinRel( weight.integral( 1., 5. ) ) );
      } // THEN

      // test results taken from the integration tests (times 2)

      THEN( "integration with histogram interpolation can be performed" ) {

        CHECK_THAT( 2., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-lin interpolation can be performed" ) {

        CHECK_THAT( 5., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-log interpolation can be performed" ) {

        CHECK_THAT( 2. * 2.67191487733311, WithinRel( weight.integral( 1., 2., LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-lin interpolation can be performed" ) {

        CHECK_THAT( 2. * 2.16404256133345, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LogLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-log interpolation can be performed" ) {

        CHECK_THAT( 2. * 2.33333333333333, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LogLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with coulomb interpolation can be performed" ) {

        // test values taken from integration::coulombMean
        CHECK_THAT( 2 * 116.47154112769871, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 2., 2., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
      } // THEN

      THEN( "integration with multiple panels can be performed" ) {

        CHECK_THAT( 14., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "overrides with 2 panels work as intended" ) {

        // histogram simplification
        CHECK_THAT( 5., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 5., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 5., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2 * 116.47154112769871, WithinRel( weight.integral( 2., 7., HistogramPanel( 2., 7., 1., 4. ), CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );
        CHECK_THAT( 2 * 116.47154112769871, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ), HistogramPanel( 2., 7., 1., 4. ) ), 1e-12 ) );
        CHECK_THAT( 2 * 116.47154112769871, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ), 1e-12 ) );

        // log-lin simplification
        CHECK_THAT( 2 * 5.410106403333613, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ), LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2 * 5.410106403333613, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 16. ) ) ) );

        // log-log simplification
        CHECK_THAT( 2 * 6.2, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2 * 6.2, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 16. ) ) ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
