// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;
using Catch::Matchers::WithinAbs;

// what we are testing
#include "scion/math/Integrate.hpp"
#include "scion/math/InterpolationTable.hpp"

// other includes

// convenience typedefs
using namespace njoy::scion;
template < typename X, typename Y = X >
using InterpolationTable = math::InterpolationTable< X, Y >;
using InterpolationType = interpolation::InterpolationType;
using ConstantWeightFunction = math::ConstantWeightFunction< double, double >;

SCENARIO( "LegendreSeries" ) {

      std::vector< double > x = { 1., 2., 3., 4. };
      std::vector< double > y = { 4., 3., 2., 1. };
      InterpolationType interpolant = InterpolationType::LinearLinear;

      InterpolationTable< double > table1( std::move( x ), std::move( y ), interpolant );

      ConstantWeightFunction constant( 1. );

      CHECK_THAT( 3.        , WithinRel( math::integrate( { 1., 4. }, constant )[0] ) );
      CHECK_THAT( 15. / 2.  , WithinRel( math::integrate( { 1., 4. }, constant, table1 )[0] ) );
      CHECK_THAT( 21.       , WithinRel( math::integrate( { 1., 4. }, constant, table1, table1 )[0] ) );
      CHECK_THAT( 255. / 4. , WithinRel( math::integrate( { 1., 4. }, constant, table1, table1, table1 )[0] ) );
      CHECK_THAT( 1023. / 5., WithinRel( math::integrate( { 1., 4. }, constant, table1, table1, table1, table1 )[0] ) );

} // SCENARIO
