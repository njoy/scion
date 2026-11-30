#ifndef NJOY_SCION_MATH_CUMULATIVEINTEGRATE
#define NJOY_SCION_MATH_CUMULATIVEINTEGRATE

// system includes
#include <algorithm>
#include <cassert>
#include <variant>
#include <vector>

// other includes
#include "scion/math/PanelCursor.hpp"
#include "scion/verification/ranges.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Integrator object to calculate the cumulative integral of
   *         w(x) * f(x) * ... * g(x) on a user defined grid
   */
  class CumulativeIntegrate {

    /* type aliases */

    template < typename Weight, typename... Tables >
    using IntegralType = decltype( ( ( std::declval< typename Weight::XType >()
                                       * std::declval< typename Weight::YType >() )
                                     * ... * std::declval< typename Tables::YType >() ) );

    /* auxiliary functions */

    /**
     *  @brief Retrieve the interpolation region that contains the requested x value
     *
     *  @param table   the table
     *  @param x       the x value
     */
    template < typename Table, typename X = typename Table::XType >
    static const auto& region( const Table& table, const X& x ) {

      std::size_t index = 0;

      if ( table.numberRegions() > 1 ) {

        // get the table that has to interpolate on this value
        auto compare = [&] ( const X& value, std::size_t boundary ) {

          return value < table.x()[boundary];
        };
        auto bIter = std::upper_bound( table.boundaries().begin(),
                                       table.boundaries().end(), x, compare );
        if ( table.boundaries().end() == bIter ) {

          --bIter;
        }
        index = std::distance( table.boundaries().begin(), bIter );
      }

      return table.tables()[index];
    }

    /**
     *  @brief Accumulate the integral over the panels between lower and end
     *
     *  @param grid      the grid on which the cumulative integral is requested
     *  @param result    the cumulative integral values
     *  @param lower     the current lower limit
     *  @param end       the upper limit of the current set of interpolation regions
     *  @param index     the index of the next grid value to be assigned
     *  @param running   the running integral value
     *  @param weight    the weight function
     *  @param cursors   the panel cursors for each table
     */
    template < typename Weight, typename I, typename... Regions >
    static void walk( const std::vector< typename Weight::XType >& grid,
                      std::vector< I >& result,
                      typename Weight::XType& lower, const typename Weight::XType& end,
                      std::size_t& index, I& running,
                      const Weight& weight,
                      PanelCursor< Regions >... cursors ) {

      while ( lower < end ) {

        //! @todo verify performance and optimise if need be
        const typename Weight::XType upper = std::min( { end, grid[ index ], cursors.upper()... } );

        running += weight.integral( lower, upper, cursors.panel()... );
        lower = upper;

        while ( ( index < grid.size() ) && ( grid[ index ] <= lower ) ) {

          result[ index ] = running;
          ++index;
        }
        ( cursors.advance( lower ), ... );
      }
    }

  public:

    /**
     *  @brief Calculate the cumulative integral of w(x) * f(x) * ... * g(x) on a grid
     *
     *  @param grid     the grid
     *  @param weight   the weight function
     *  @param tables   the tables used in the integration
     */
    template < typename Weight, typename... Tables >
    std::vector< IntegralType< Weight, Tables... > >
    operator()( const std::vector< typename Weight::XType >& grid,
                const Weight& weight, const Tables&... tables ) const {

      assert( verification::isSorted( grid ) );

      using X = typename Weight::XType;
      using I = IntegralType< Weight, Tables... >;

      std::vector< I > result( grid.size(), I( 0 ) );
      if ( grid.empty() ) {

        return result;
      }

      X lower = std::max( { grid.front(), tables.lowerLimit()... } );
      const X upper = std::min( { grid.back(), tables.upperLimit()... } );

      if ( lower < upper ) {

        auto iter = std::upper_bound( grid.begin(), grid.end(), lower );
        std::size_t index =  std::distance( grid.begin(), iter );
        I running = I( 0 );

        auto apply_walk = [&] ( const auto&... regions ) {

          const X end = std::min( { upper, regions.x().back()... } );
          walk( grid, result, lower, end, index, running, weight, PanelCursor( regions, lower )... );
        };

        while ( lower < upper ) {

          std::visit( apply_walk, region( tables, lower )... );
        }

        std::fill( std::next( result.begin(), index ), result.end(), running );
      }

      return result;
    }

    /**
     *  @brief Calculate the cumulative integral of w(x) * f(x) * ... * g(x) over the
     *         intersecting domain of the tables
     *
     *  @param weight   the weight function
     *  @param table    the first table used in the integration
     *  @param tables   the other tables used in the integration
     */
    template < typename Weight, typename Table, typename... Tables >
    IntegralType< Weight, Table, Tables... >
    operator()( const Weight& weight, const Table& table, const Tables&... tables ) const {

      using X = typename Weight::XType;

      std::vector< X > domain( { std::max( { table.lowerLimit(), tables.lowerLimit()... } ),
                                 std::min( { table.upperLimit(), tables.upperLimit()... } ) } );

      return this->operator()( domain, weight, table, tables... )[0];
    }
  };

  inline constexpr CumulativeIntegrate cumulativeIntegrate{};

} // math namespace
} // scion namespace
} // njoy namespace

#endif
