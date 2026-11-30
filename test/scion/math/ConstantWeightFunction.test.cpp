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

      THEN( "the weight function can be constructed and members can be tested" ) {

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

      THEN( "integration with histogram interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 2., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 1., WithinRel( weight.integral( 1.25, 1.75, HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1.25, 1.25, HistogramPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 1., WithinRel( weight.integral( 1. , 1.5, HistogramPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 1., WithinRel( weight.integral( 1.5, 2. , HistogramPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-lin interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 5., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2.5, WithinRel( weight.integral( 1.25, 1.75, LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0. , WithinRel( weight.integral( 1.25, 1.25, LinLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 1.75, WithinRel( weight.integral( 1. , 1.5, LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 3.25, WithinRel( weight.integral( 1.5, 2. , LinLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with lin-log interpolation can be performed" ) {

        // this value was calculated using Wolfram alpha using this command:
        // "integrate ( 1 + 3 / ln(2) * ln(x) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 2. * 2.67191487733311, WithinRel( weight.integral( 1., 2., LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1., 1., LinLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2. * 1.36734042364137, WithinRel( weight.integral( 1.25, 1.75, LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1.25, 1.25, LinLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 2. * 0.96828869191176, WithinRel( weight.integral( 1. , 1.5, LinLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2. * 1.70362618542135, WithinRel( weight.integral( 1.5, 2. , LinLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-lin interpolation can be performed" ) {

        // this value was calculated using Wolfram alpha using this command:
        // "integrate exp( ln(4) (x-1) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 2. * 2.16404256133345, WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1., 1., LogLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2. * 1.02013944659679, WithinRel( weight.integral( 1.25, 1.75, LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1.25, 1.25, LogLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 2. * 0.72134752044448, WithinRel( weight.integral( 1. , 1.5, LogLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2. * 1.44269504088896, WithinRel( weight.integral( 1.5, 2. , LogLinPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with log-log interpolation can be performed" ) {

        // this value was calculated using Wolfram alpha using this command:
        // "integrate exp( ln(4)/ln(2) ln(x) ) dx between 1 and 2"

        // integral limits are equal to panel limits
        CHECK_THAT( 2. * 2.33333333333333, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1., 1., LogLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2. * 1.13541666666666, WithinRel( weight.integral( 1.25, 1.75, LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0.                   , WithinRel( weight.integral( 1.25, 1.25, LogLogPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 2. * 0.79166666666666, WithinRel( weight.integral( 1. , 1.5, LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2. * 1.54166666666666, WithinRel( weight.integral( 1.5, 2. , LogLogPanel( 1., 2., 1., 4. ) ) ) );
      } // THEN

      THEN( "integration with coulomb interpolation can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 2 * 116.47154112769871, WithinRel( weight.integral( 2., 7., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
        CHECK_THAT( 0.                    , WithinRel( weight.integral( 2., 2., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );

        // integral limits are between panel limits
        CHECK_THAT( 2 * 73.019998703825010, WithinRel( weight.integral( 3., 6., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
        CHECK_THAT( 0.                    , WithinRel( weight.integral( 3., 3., CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT(  93.26659449384429479, WithinRel( weight.integral( 2. , 4.5, CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
        CHECK_THAT( 139.67648776155351698, WithinRel( weight.integral( 4.5, 7. , CoulombPanel( 2., 7., 10., 30., 0.3 ) ) ) );
      } // THEN

      THEN( "integration with multiple panels can be performed" ) {

        // integral limits are equal to panel limits
        CHECK_THAT( 14., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 0. , WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 2., 1., 4. ), LinLinPanel( 1., 2., 1., 4. ) ) ) );

        // integral limits are between panel limits or for panels with overlapping domains
        CHECK_THAT( 16., WithinRel( weight.integral( 1.5, 2.5, HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 0., 4., 0., 8. ) ) ) );
        CHECK_THAT( 16., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 0., 4., 0., 8. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
        CHECK_THAT( 74. / 3., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 74. / 3., WithinRel( weight.integral( 1.5, 2.5, LinLinPanel( 1., 3., 1., 5. ), LinLinPanel( 0., 4., 0., 8. ) ) ) );

        CHECK_THAT( 38. / 3., WithinRel( weight.integral( 1., 2., LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 0.      , WithinRel( weight.integral( 1., 1., LinLinPanel( 0., 4., 0., 8. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );

        // integral limits are an internal point and a panel limit
        CHECK_THAT( 8., WithinRel( weight.integral( 1., 2., HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 8., WithinRel( weight.integral( 1., 2., LinLinPanel( 1., 3., 1., 5. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., HistogramPanel( 1., 3., 2., 5. ), LinLinPanel( 1., 3., 1., 5. ) ) ) );
        CHECK_THAT( 0., WithinRel( weight.integral( 1., 1., LinLinPanel( 1., 3., 1., 5. ), HistogramPanel( 1., 3., 2., 5. ) ) ) );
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

        CHECK_THAT( 60. / std::log( 6. ), WithinRel( weight.integral( 1., 2., LogLinPanel( 0., 3., 1., 27. ), LogLinPanel( 1., 4., 2., 16. ) ) ) );
        CHECK_THAT( 60. / std::log( 6. ), WithinRel( weight.integral( 1., 2., LogLinPanel( 1., 4., 2., 16. ), LogLinPanel( 0., 3., 1., 27. ) ) ) );
        CHECK_THAT( 0.                  , WithinRel( weight.integral( 1.5, 1.5, LogLinPanel( 0., 3., 1., 27. ), LogLinPanel( 1., 4., 2., 16. ) ) ) );

        // log-log simplification
        CHECK_THAT( 2 * 6.2, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 4. ), LogLogPanel( 1., 2., 1., 4. ) ) ) );
        CHECK_THAT( 2 * 6.2, WithinRel( weight.integral( 1., 2., LogLogPanel( 1., 2., 1., 16. ) ) ) );

        CHECK_THAT( 15., WithinRel( weight.integral( 1., 2., LogLogPanel( 0.5, 4., 0.25, 16. ), LogLogPanel( 0.5, 4., 1., 8. ) ), 1e-12 ) );
        CHECK_THAT( 15., WithinRel( weight.integral( 1., 2., LogLogPanel( 0.5, 4., 1., 8. ), LogLogPanel( 0.5, 4., 0.25, 16. ) ), 1e-12 ) );
        CHECK_THAT( 0. , WithinRel( weight.integral( 1.5, 1.5, LogLogPanel( 0.5, 4., 0.25, 16. ), LogLogPanel( 0.5, 4., 1., 8. ) ) ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
