// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/LogLinearTable.hpp"

// includes for test result generation
// #include <iostream>
// #include <iomanip>
// #include "scion/integration/GaussLegendre/64.hpp"

// other includes
#include "utility/IteratorView.hpp"
#include "scion/math/ConstantWeightFunction.hpp"
#include "scion/math/MeanWeightFunction.hpp"

// convenience typedefs
using namespace njoy::scion;
template < typename X, typename Y = X,
           typename XContainer = std::vector< X >,
           typename YContainer = std::vector< Y > >
using LogLinearTable = math::LogLinearTable< X, Y, XContainer, YContainer >;
using InterpolationType = interpolation::InterpolationType;
template < typename X, typename Y = X, typename W = X >
using ConstantWeightFunction = math::ConstantWeightFunction< X, W >;
template < typename X, typename Y = X, typename W = X >
using MeanWeightFunction = math::MeanWeightFunction< X >;

SCENARIO( "LogLinearTable" ) {

  ConstantWeightFunction< double > constant( 1. );
  MeanWeightFunction< double > mean;

  GIVEN( "tabulated data" ) {

    WHEN( "the data is given explicitly using vectors" ) {

      std::vector< double > x = { 1., 2., 3., 4. };
      std::vector< double > y = { 4., 3., 2., 1. };

      LogLinearTable< double > chunk( std::move( x ), std::move( y ) );

      THEN( "a LogLinearTable can be constructed and members can be tested" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLinear
                        == LogLinearTable< double >::interpolation() );
        CHECK( InterpolationType::LogLinear == chunk.interpolation() );
        CHECK( 4 == chunk.numberPoints() );
        CHECK( 3 == chunk.numberPanels() );
        CHECK( 4 == chunk.x().size() );
        CHECK( 4 == chunk.y().size() );
        CHECK_THAT( 1., WithinRel( chunk.x()[0] ) );
        CHECK_THAT( 2., WithinRel( chunk.x()[1] ) );
        CHECK_THAT( 3., WithinRel( chunk.x()[2] ) );
        CHECK_THAT( 4., WithinRel( chunk.x()[3] ) );
        CHECK_THAT( 4., WithinRel( chunk.y()[0] ) );
        CHECK_THAT( 3., WithinRel( chunk.y()[1] ) );
        CHECK_THAT( 2., WithinRel( chunk.y()[2] ) );
        CHECK_THAT( 1., WithinRel( chunk.y()[3] ) );

        CHECK_THAT( 1., WithinRel( chunk.lowerLimit() ) );
        CHECK_THAT( 4., WithinRel( chunk.upperLimit() ) );
      } // THEN

      THEN( "panels can be created from the table" ) {

        auto first = chunk.panel( 0 );
        CHECK_THAT( 1., WithinRel( first.xLeft() ) );
        CHECK_THAT( 2., WithinRel( first.xRight() ) );
        CHECK_THAT( 4., WithinRel( first.yLeft() ) );
        CHECK_THAT( 3., WithinRel( first.yRight() ) );
        CHECK( InterpolationType::LogLinear == first.type() );
        CHECK_THAT( 3.46410161513775, WithinRel( first( 1.5 ) ) );

        auto last = chunk.panel( 2 );
        CHECK_THAT( 3., WithinRel( last.xLeft() ) );
        CHECK_THAT( 4., WithinRel( last.xRight() ) );
        CHECK_THAT( 2., WithinRel( last.yLeft() ) );
        CHECK_THAT( 1., WithinRel( last.yRight() ) );
        CHECK( InterpolationType::LogLinear == last.type() );
        CHECK_THAT( 1.41421356237309, WithinRel( last( 3.5 ) ) );
      } // THEN

      THEN( "a LogLinearTable can be evaluated" ) {

        // values of x in the x grid
        CHECK_THAT( 4., WithinRel( chunk( 1. ) ) );
        CHECK_THAT( 3., WithinRel( chunk( 2. ) ) );
        CHECK_THAT( 2., WithinRel( chunk( 3. ) ) );
        CHECK_THAT( 1., WithinRel( chunk( 4. ) ) );

        // values of x outside the x grid
        CHECK_THAT( 0., WithinRel( chunk( 0. ) ) );
        CHECK_THAT( 0., WithinRel( chunk( 5. ) ) );

        // values of x inside the x grid
        CHECK_THAT( 3.46410161513775, WithinRel( chunk( 1.5 ) ) );
        CHECK_THAT( 2.44948974278318, WithinRel( chunk( 2.5 ) ) );
        CHECK_THAT( 1.41421356237309, WithinRel( chunk( 3.5 ) ) );
      } // THEN

      THEN( "a LogLinearTable can be integrated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // std::cout << std::setprecision(15) << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. )
        //                                     + integrator( chunk, 3.,  4. ) << std::endl;
        // std::cout << std::setprecision(15) << chunk.integrate( constant ) << std::endl;
        CHECK_THAT( 7.3850580000476, WithinRel( chunk.integrate( constant ) ) );
      } // THEN

      THEN( "the cumulative integral of a LogLinearTable can be calculated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // std::cout << std::setprecision(15) << integrator( chunk, 1.,  2. ) << ' '
        //                                    << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. ) << ' '
        //                                    << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. )
        //                                     + integrator( chunk, 3.,  4. ) << std::endl;
        std::vector< double > cumulative = { 0., 0., 0., 0. };
        chunk.cumulativeIntegrate( cumulative.begin(), constant );
        CHECK( 4 == cumulative.size() );
        CHECK_THAT( 0.              , WithinRel( cumulative[0] ) );
        CHECK_THAT( 3.47605949678221, WithinRel( cumulative[1] ) );
        CHECK_THAT( 5.94236295915864, WithinRel( cumulative[2] ) );
        CHECK_THAT( 7.3850580000476 , WithinRel( cumulative[3] ) );
      } // THEN

      THEN( "the first raw moment of a LogLinearTable can be calculated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // auto functor = [&chunk] ( auto&& x ) { return x * chunk( x ); };
        // std::cout << std::setprecision(15) << integrator( functor, 1.,  2. )
        //                                     + integrator( functor, 2.,  3. )
        //                                     + integrator( functor, 3.,  4. ) << std::endl;
        // std::cout << std::setprecision(15) << chunk.integrate( mean ) << std::endl;
        CHECK_THAT( 16.180282462919, WithinRel( chunk.integrate( mean ) ) );
      } // THEN

      THEN( "the integral over a set of groups can be calculated" ) {

        std::vector< double > boundaries = { 0.5, 1.5, 2., 3.25, 5. };

        std::vector< double > integrals = { 0., 0., 0., 0. };
        chunk.integrate( constant, boundaries, integrals );

        CHECK( 4 == integrals.size() );
        CHECK_THAT( 1.86281467001065, WithinRel( integrals[0] ) );
        CHECK_THAT( 1.61324482677155, WithinRel( integrals[1] ) );
        CHECK_THAT( 2.92537936777868, WithinRel( integrals[2] ) );
        CHECK_THAT( 0.983619135486718, WithinRel( integrals[3] ) );

        std::vector< double > moments = { 0., 0., 0., 0. };
        chunk.integrate( mean, boundaries, moments );

        CHECK( 4 == moments.size() );
        CHECK_THAT( 2.31735763588732, WithinRel( moments[0] ) );
        CHECK_THAT( 2.81351299571804, WithinRel( moments[1] ) );
        CHECK_THAT( 7.51560847275822, WithinRel( moments[2] ) );
        CHECK_THAT( 3.53380335855529, WithinRel( moments[3] ) );

        CHECK_THAT( chunk.integrate( constant ),
                    WithinRel( integrals[0] + integrals[1] + integrals[2] + integrals[3] ) );
      } // THEN

      THEN( "a LogLinearTable can be linearised" ) {

        auto linear = chunk.linearise();

        CHECK( 21 == linear.first.size() );
        CHECK( 21 == linear.second.size() );

        CHECK_THAT( 1.   , WithinRel( linear.first[0] ) );
        CHECK_THAT( 1.25 , WithinRel( linear.first[1] ) );
        CHECK_THAT( 1.5  , WithinRel( linear.first[2] ) );
        CHECK_THAT( 1.75 , WithinRel( linear.first[3] ) );
        CHECK_THAT( 2    , WithinRel( linear.first[4] ) );
        CHECK_THAT( 2.125, WithinRel( linear.first[5] ) );
        CHECK_THAT( 2.25 , WithinRel( linear.first[6] ) );
        CHECK_THAT( 2.375, WithinRel( linear.first[7] ) );
        CHECK_THAT( 2.5  , WithinRel( linear.first[8] ) );
        CHECK_THAT( 2.625, WithinRel( linear.first[9] ) );
        CHECK_THAT( 2.75 , WithinRel( linear.first[10] ) );
        CHECK_THAT( 2.875, WithinRel( linear.first[11] ) );
        CHECK_THAT( 3.   , WithinRel( linear.first[12] ) );
        CHECK_THAT( 3.125, WithinRel( linear.first[13] ) );
        CHECK_THAT( 3.25 , WithinRel( linear.first[14] ) );
        CHECK_THAT( 3.375, WithinRel( linear.first[15] ) );
        CHECK_THAT( 3.5  , WithinRel( linear.first[16] ) );
        CHECK_THAT( 3.625, WithinRel( linear.first[17] ) );
        CHECK_THAT( 3.75 , WithinRel( linear.first[18] ) );
        CHECK_THAT( 3.875, WithinRel( linear.first[19] ) );
        CHECK_THAT( 4.   , WithinRel( linear.first[20] ) );

        CHECK_THAT( 4.              , WithinRel( linear.second[0] ) );
        CHECK_THAT( 3.72241943640840, WithinRel( linear.second[1] ) );
        CHECK_THAT( 3.46410161513775, WithinRel( linear.second[2] ) );
        CHECK_THAT( 3.22370979547063, WithinRel( linear.second[3] ) );
        CHECK_THAT( 3.              , WithinRel( linear.second[4] ) );
        CHECK_THAT( 2.85173947486242, WithinRel( linear.second[5] ) );
        CHECK_THAT( 2.71080601082953, WithinRel( linear.second[6] ) );
        CHECK_THAT( 2.57683750325897, WithinRel( linear.second[7] ) );
        CHECK_THAT( 2.44948974278318, WithinRel( linear.second[8] ) );
        CHECK_THAT( 2.32843553092180, WithinRel( linear.second[9] ) );
        CHECK_THAT( 2.21336383940064, WithinRel( linear.second[10] ) );
        CHECK_THAT( 2.10397901101729, WithinRel( linear.second[11] ) );
        CHECK_THAT( 2.              , WithinRel( linear.second[12] ) );
        CHECK_THAT( 1.83400808640934, WithinRel( linear.second[13] ) );
        CHECK_THAT( 1.68179283050743, WithinRel( linear.second[14] ) );
        CHECK_THAT( 1.54221082540794, WithinRel( linear.second[15] ) );
        CHECK_THAT( 1.41421356237309, WithinRel( linear.second[16] ) );
        CHECK_THAT( 1.29683955465101, WithinRel( linear.second[17] ) );
        CHECK_THAT( 1.18920711500272, WithinRel( linear.second[18] ) );
        CHECK_THAT( 1.09050773266526, WithinRel( linear.second[19] ) );
        CHECK_THAT( 1.              , WithinRel( linear.second[20] ) );
      } // THEN

      THEN( "the domain can be tested" ) {

        CHECK( true == chunk.isInside( 1.0 ) );
        CHECK( true == chunk.isInside( 2.5 ) );
        CHECK( true == chunk.isInside( 4.0 ) );

        CHECK( false == chunk.isContained( 1.0 ) );
        CHECK( true == chunk.isContained( 2.5 ) );
        CHECK( false == chunk.isContained( 4.0 ) );
      } // THEN
    } // WHEN

    WHEN( "the data is given explicitly using iterator views" ) {

      using View = njoy::utility::IteratorView< std::vector< double >::const_iterator >;

      const std::vector< double > xvalues= { 1., 2., 3., 4. };
      const std::vector< double > yvalues = { 4., 3., 2., 1. };

      View x = njoy::utility::make_view( xvalues );
      View y = njoy::utility::make_view( yvalues );

      LogLinearTable< double, double, View, View > chunk( std::move( x ), std::move( y ) );

      THEN( "a LogLinearTable can be constructed and members can be tested" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLinear
                        == LogLinearTable< double, double, View, View >::interpolation() );
        CHECK( InterpolationType::LogLinear == chunk.interpolation() );
        CHECK( 4 == chunk.numberPoints() );
        CHECK( 3 == chunk.numberPanels() );
        CHECK( 4 == chunk.x().size() );
        CHECK( 4 == chunk.y().size() );
        CHECK_THAT( 1., WithinRel( chunk.x()[0] ) );
        CHECK_THAT( 2., WithinRel( chunk.x()[1] ) );
        CHECK_THAT( 3., WithinRel( chunk.x()[2] ) );
        CHECK_THAT( 4., WithinRel( chunk.x()[3] ) );
        CHECK_THAT( 4., WithinRel( chunk.y()[0] ) );
        CHECK_THAT( 3., WithinRel( chunk.y()[1] ) );
        CHECK_THAT( 2., WithinRel( chunk.y()[2] ) );
        CHECK_THAT( 1., WithinRel( chunk.y()[3] ) );

        CHECK_THAT( 1., WithinRel( chunk.lowerLimit() ) );
        CHECK_THAT( 4., WithinRel( chunk.upperLimit() ) );
      } // THEN

      THEN( "panels can be created from the table" ) {

        auto first = chunk.panel( 0 );
        CHECK_THAT( 1., WithinRel( first.xLeft() ) );
        CHECK_THAT( 2., WithinRel( first.xRight() ) );
        CHECK_THAT( 4., WithinRel( first.yLeft() ) );
        CHECK_THAT( 3., WithinRel( first.yRight() ) );
        CHECK( InterpolationType::LogLinear == first.type() );
        CHECK_THAT( 3.46410161513775, WithinRel( first( 1.5 ) ) );

        auto last = chunk.panel( 2 );
        CHECK_THAT( 3., WithinRel( last.xLeft() ) );
        CHECK_THAT( 4., WithinRel( last.xRight() ) );
        CHECK_THAT( 2., WithinRel( last.yLeft() ) );
        CHECK_THAT( 1., WithinRel( last.yRight() ) );
        CHECK( InterpolationType::LogLinear == last.type() );
        CHECK_THAT( 1.41421356237309, WithinRel( last( 3.5 ) ) );
      } // THEN

      THEN( "a LogLinearTable can be evaluated" ) {

        // values of x in the x grid
        CHECK_THAT( 4., WithinRel( chunk( 1. ) ) );
        CHECK_THAT( 3., WithinRel( chunk( 2. ) ) );
        CHECK_THAT( 2., WithinRel( chunk( 3. ) ) );
        CHECK_THAT( 1., WithinRel( chunk( 4. ) ) );

        // values of x outside the x grid
        CHECK_THAT( 0., WithinRel( chunk( 0. ) ) );
        CHECK_THAT( 0., WithinRel( chunk( 5. ) ) );

        // values of x inside the x grid
        CHECK_THAT( 3.46410161513775, WithinRel( chunk( 1.5 ) ) );
        CHECK_THAT( 2.44948974278318, WithinRel( chunk( 2.5 ) ) );
        CHECK_THAT( 1.41421356237309, WithinRel( chunk( 3.5 ) ) );
      } // THEN

      THEN( "a LogLinearTable can be integrated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // std::cout << std::setprecision(15) << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. )
        //                                     + integrator( chunk, 3.,  4. ) << std::endl;
        // std::cout << std::setprecision(15) << chunk.integrate( constant ) << std::endl;
        CHECK_THAT( 7.385058000047600, WithinRel( chunk.integrate( constant ) ) );
      } // THEN

      THEN( "the cumulative integral of a LogLinearTable can be calculated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // std::cout << std::setprecision(15) << integrator( chunk, 1.,  2. ) << ' '
        //                                    << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. ) << ' '
        //                                    << integrator( chunk, 1.,  2. )
        //                                     + integrator( chunk, 2.,  3. )
        //                                     + integrator( chunk, 3.,  4. ) << std::endl;
        std::vector< double > cumulative = { 0., 0., 0., 0. };
        chunk.cumulativeIntegrate( cumulative.begin(), constant );
        CHECK( 4 == cumulative.size() );
        CHECK_THAT( 0.              , WithinRel( cumulative[0] ) );
        CHECK_THAT( 3.47605949678221, WithinRel( cumulative[1] ) );
        CHECK_THAT( 5.94236295915864, WithinRel( cumulative[2] ) );
        CHECK_THAT( 7.3850580000476 , WithinRel( cumulative[3] ) );
      } // THEN

      THEN( "the first raw moment of a LogLinearTable can be calculated" ) {

        // generate test result using Gauss-Legendre quadrature
        // integration::GaussLegendre< 64, double > integrator{};
        // auto functor = [&chunk] ( auto&& x ) { return x * chunk( x ); };
        // std::cout << std::setprecision(15) << integrator( functor, 1.,  2. )
        //                                     + integrator( functor, 2.,  3. )
        //                                     + integrator( functor, 3.,  4. ) << std::endl;
        // std::cout << std::setprecision(15) << chunk.integrate( mean ) << std::endl;
        CHECK_THAT( 16.180282462919, WithinRel( chunk.integrate( mean ) ) );
      } // THEN

      THEN( "the integral over a set of groups can be calculated" ) {

        std::vector< double > boundaries = { 0.5, 1.5, 2., 3.25, 5. };

        std::vector< double > integrals = { 0., 0., 0., 0. };
        chunk.integrate( constant, boundaries, integrals );

        CHECK( 4 == integrals.size() );
        CHECK_THAT( 1.86281467001065, WithinRel( integrals[0] ) );
        CHECK_THAT( 1.61324482677155, WithinRel( integrals[1] ) );
        CHECK_THAT( 2.92537936777868, WithinRel( integrals[2] ) );
        CHECK_THAT( 0.983619135486718, WithinRel( integrals[3] ) );

        std::vector< double > moments = { 0., 0., 0., 0. };
        chunk.integrate( mean, boundaries, moments );

        CHECK( 4 == moments.size() );
        CHECK_THAT( 2.31735763588732, WithinRel( moments[0] ) );
        CHECK_THAT( 2.81351299571804, WithinRel( moments[1] ) );
        CHECK_THAT( 7.51560847275822, WithinRel( moments[2] ) );
        CHECK_THAT( 3.53380335855529, WithinRel( moments[3] ) );

        CHECK_THAT( chunk.integrate( constant ),
                    WithinRel( integrals[0] + integrals[1] + integrals[2] + integrals[3] ) );
      } // THEN

      THEN( "a LogLinearTable can be linearised" ) {

        auto linear = chunk.linearise();

        CHECK( 21 == linear.first.size() );
        CHECK( 21 == linear.second.size() );

        CHECK_THAT( 1.   , WithinRel( linear.first[0] ) );
        CHECK_THAT( 1.25 , WithinRel( linear.first[1] ) );
        CHECK_THAT( 1.5  , WithinRel( linear.first[2] ) );
        CHECK_THAT( 1.75 , WithinRel( linear.first[3] ) );
        CHECK_THAT( 2    , WithinRel( linear.first[4] ) );
        CHECK_THAT( 2.125, WithinRel( linear.first[5] ) );
        CHECK_THAT( 2.25 , WithinRel( linear.first[6] ) );
        CHECK_THAT( 2.375, WithinRel( linear.first[7] ) );
        CHECK_THAT( 2.5  , WithinRel( linear.first[8] ) );
        CHECK_THAT( 2.625, WithinRel( linear.first[9] ) );
        CHECK_THAT( 2.75 , WithinRel( linear.first[10] ) );
        CHECK_THAT( 2.875, WithinRel( linear.first[11] ) );
        CHECK_THAT( 3.   , WithinRel( linear.first[12] ) );
        CHECK_THAT( 3.125, WithinRel( linear.first[13] ) );
        CHECK_THAT( 3.25 , WithinRel( linear.first[14] ) );
        CHECK_THAT( 3.375, WithinRel( linear.first[15] ) );
        CHECK_THAT( 3.5  , WithinRel( linear.first[16] ) );
        CHECK_THAT( 3.625, WithinRel( linear.first[17] ) );
        CHECK_THAT( 3.75 , WithinRel( linear.first[18] ) );
        CHECK_THAT( 3.875, WithinRel( linear.first[19] ) );
        CHECK_THAT( 4.   , WithinRel( linear.first[20] ) );

        CHECK_THAT( 4.              , WithinRel( linear.second[0] ) );
        CHECK_THAT( 3.72241943640840, WithinRel( linear.second[1] ) );
        CHECK_THAT( 3.46410161513775, WithinRel( linear.second[2] ) );
        CHECK_THAT( 3.22370979547063, WithinRel( linear.second[3] ) );
        CHECK_THAT( 3               , WithinRel( linear.second[4] ) );
        CHECK_THAT( 2.85173947486242, WithinRel( linear.second[5] ) );
        CHECK_THAT( 2.71080601082953, WithinRel( linear.second[6] ) );
        CHECK_THAT( 2.57683750325897, WithinRel( linear.second[7] ) );
        CHECK_THAT( 2.44948974278318, WithinRel( linear.second[8] ) );
        CHECK_THAT( 2.32843553092180, WithinRel( linear.second[9] ) );
        CHECK_THAT( 2.21336383940064, WithinRel( linear.second[10] ) );
        CHECK_THAT( 2.10397901101729, WithinRel( linear.second[11] ) );
        CHECK_THAT( 2.              , WithinRel( linear.second[12] ) );
        CHECK_THAT( 1.83400808640934, WithinRel( linear.second[13] ) );
        CHECK_THAT( 1.68179283050743, WithinRel( linear.second[14] ) );
        CHECK_THAT( 1.54221082540794, WithinRel( linear.second[15] ) );
        CHECK_THAT( 1.41421356237309, WithinRel( linear.second[16] ) );
        CHECK_THAT( 1.29683955465101, WithinRel( linear.second[17] ) );
        CHECK_THAT( 1.18920711500272, WithinRel( linear.second[18] ) );
        CHECK_THAT( 1.09050773266526, WithinRel( linear.second[19] ) );
        CHECK_THAT( 1.              , WithinRel( linear.second[20] ) );
      } // THEN

      THEN( "the domain can be tested" ) {

        CHECK( true == chunk.isInside( 1.0 ) );
        CHECK( true == chunk.isInside( 2.5 ) );
        CHECK( true == chunk.isInside( 4.0 ) );

        CHECK( false == chunk.isContained( 1.0 ) );
        CHECK( true == chunk.isContained( 2.5 ) );
        CHECK( false == chunk.isContained( 4.0 ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "invalid data for a LogLinearTable object" ) {

    WHEN( "there are not enough values in the x or y grid" ) {

      std::vector< double > empty = {};
      std::vector< double > one = { 1. };

      THEN( "an exception is thrown" ) {

        CHECK_THROWS( LogLinearTable< double >( empty, empty ) );
        CHECK_THROWS( LogLinearTable< double >( one, one ) );
      } // THEN
    } // WHEN

    WHEN( "the x and y grid do not have the same number of points" ) {

      std::vector< double > x = { 1., 2., 3., 4. };
      std::vector< double > y = { 4., 3., 2. };

      THEN( "an exception is thrown" ) {

        CHECK_THROWS( LogLinearTable< double >( std::move( x ), std::move( y ) ) );
      } // THEN
    } // WHEN

    WHEN( "the x grid is not sorted" ) {

      std::vector< double > x = { 1., 3., 2., 4. };
      std::vector< double > y = { 4., 3., 2., 1. };

      THEN( "an exception is thrown" ) {

        CHECK_THROWS( LogLinearTable< double >( std::move( x ), std::move( y ) ) );
      } // THEN
    } // WHEN

    WHEN( "the x grid has a duplicate point" ) {

      std::vector< double > x = { 1., 2., 2., 4. };
      std::vector< double > y = { 4., 3., 2., 1. };

      THEN( "an exception is thrown" ) {

        CHECK_THROWS( LogLinearTable< double >( std::move( x ), std::move( y ) ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
