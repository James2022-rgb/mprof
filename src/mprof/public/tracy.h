#pragma once

#if !defined(MPROF_ENABLE_TRACY)
# error "Sanity check: MPROF_ENABLE_TRACY must be defined"
#endif

#if !defined(TRACY_ENABLE)
# error "Sanity check: TRACY_ENABLE must be defined"
#endif

#if defined(TRACY_ENABLE)
# define MPROF_INTERNAL_TRACY_ENABLE TRACY_ENABLE
#else
# define MPROF_INTERNAL_TRACY_ENABLE 0
#endif

// external headers -------------------------------------
#if MPROF_ENABLE_TRACY && MPROF_INTERNAL_TRACY_ENABLE
# include "tracy/Tracy.hpp"
#endif

#if MPROF_ENABLE_TRACY && MPROF_INTERNAL_TRACY_ENABLE

# define MPROF_TracyNoop TracyNoop

# define MPROF_TracyFrameMark FrameMark
# define MPROF_TracyFrameMarkNamed( name ) FrameMarkNamed( name )
# define MPROF_TracyFrameMarkStart( name ) FrameMarkStart( name )
# define MPROF_TracyFrameMarkEnd( name ) FrameMarkEnd( name )

# define MPROF_TracyZoneNamed( varname, active ) ZoneNamed( varname, active )
# define MPROF_TracyZoneNamedN( varname, name, active ) ZoneNamedN( varname, name, active ) 
# define MPROF_TracyZoneNamedC( varname, color, active ) ZoneNamedC( varname, color, active )
# define MPROF_TracyZoneNamedNC( varname, name, color, active ) ZoneNamedNC( varname, name, color, active )

# define MPROF_TracyZoneTransient( varname, active ) ZoneTransient( varname, active )
# define MPROF_TracyZoneTransientN( varname, name, active ) ZoneTransientN( varname, name, active )
# define MPROF_TracyZoneTransientNC( varname, name, color, active ) ZoneTransientNC( varname, name, color, active )

# define MPROF_TracyZoneScoped ZoneScoped
# define MPROF_TracyZoneScopedN( name ) ZoneScopedN( name )
# define MPROF_TracyZoneScopedC( color ) ZoneScopedC( color )
# define MPROF_TracyZoneScopedNC( name, color ) ZoneScopedNC( name, color )

# define MPROF_TracyZoneValue( value ) ZoneValue( value )
# define MPROF_TracyZoneValueV( varname, value ) ZoneValueV( value )

#else

# define MPROF_TracyNoop

# define MPROF_TracyFrameMark
# define MPROF_TracyFrameMarkNamed(x)
# define MPROF_TracyFrameMarkStart(x)
# define MPROF_TracyFrameMarkEnd(x)

# define MPROF_TracyZoneNamed( varname, active )
# define MPROF_TracyZoneNamedN( varname, name, active )
# define MPROF_TracyZoneNamedC( varname, color, active )
# define MPROF_TracyZoneNamedNC( varname, name, color, active )

# define MPROF_TracyZoneTransient( varname, active )
# define MPROF_TracyZoneTransientN( varname, name, active )
# define MPROF_TracyZoneTransientNC( varname, name, color, active )

# define MPROF_TracyZoneScoped
# define MPROF_TracyZoneScopedN( name )
# define MPROF_TracyZoneScopedC( color )

# define MPROF_TracyZoneValue( value )
# define MPROF_TracyZoneValueV( varname, value )

#endif
