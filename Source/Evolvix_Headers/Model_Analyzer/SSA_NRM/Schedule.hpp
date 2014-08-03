/// 
///  @file  Schedule.hpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#ifndef SSA_SDM_Schedule_hpp
#define SSA_SDM_Schedule_hpp

#include <Evolvix_Headers/Workers/Worker_Exception.hpp>
#include <Evolvix_Headers/Evolvix.hpp>

#include <vector>


//
// TODO : Not really, but this will get my attention... If using boost multiprecision
//        library for the times, then something like:
//        static_cast<bmp::cpp_dec_float_100>(std_float_input_parameter)
//        should be able to convert regular doubles into the schedule time.
//
// TODO : Include boost multiprecision when on a nix system
//


namespace Evolvix {
    namespace Model_Analyzer {
        namespace NRM {
    ////////////////////////////////////////////////////////////////////////////////
    ///  @brief   Stores information about a Part.
    ////////////////////////////////////////////////////////////////////////////////
    class Schedule {
    public:
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Default constructor
        ///
        Schedule();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor
        ///  @param     event_id parameter is used to set the first Events ID
        ///  @param     time parameter is used to set the first events time in the schedule
        ///
        Schedule(const Evolvix::Event_ID, const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Nondefault constructor
        ///  @param     number_of_events sets the initial number of events in the schedule
        ///
        Schedule(const std::size_t);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Destructor
        ///
        ~Schedule();
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Adds a new event to the schedule
        ///  @param     event_id parameter is used to set the new Event's ID
        ///  @param     schedule_time parameter is used to set the event's time in the schedule
        ///
        void Add_Event(const Evolvix::Event_ID, const double);
        
        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Update an existing event in the schedule by it's Event ID
        ///  @param     event_id parameter says which event to update
        ///  @param     time parameter is used to set the event's new time
        ///
        void Update_Event(const Evolvix::Event_ID, const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Shift all events in the schedule by the passed in time parameter
        ///  @param     time parameter is used to set the event's new time
        ///
        void Adjust_All_Events(const double);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Remove an existing event from the schedule by Event ID
        ///  @param     event_id parameter says which Event to cancel 
        ///
        void Cancel_Event(const Evolvix::Event_ID);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Wipes all events from the schedule
        ///
        void Wipe();

        ////////////////////////////////////////////////////////////////////////////////
        ///  @brief     Says if a particular event is scheduled or not by Event ID
        ///  @param     event_id parameter indicates which event to query for
        ///  @return    boolean. True if the event is scheduled and false if it is not
        ///
        bool Scheduled_Event(const Evolvix::Event_ID);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Returns the Event ID of the next event in the schedule
        ///  @return    Evolvix::Event_ID of the next event
        ///
        Evolvix::Event_ID Next_Event() const;

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Returns the time of the next scheduled event
        ///  @return    double with the time of the next event
        ///
        double Next_Event_Time() const;

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Returns the scheduled time of the nth scheduled event
        ///  @param     event_index parameter indicates which event to query the time of
        ///  @return    double time of the event_index'th event
        ///
        double Event_Time(Evolvix::Event_ID) const;

        
    private:

        // The basic event container (might be better as a class, but is too simple for now to warrant it)
        struct Event {
            std::size_t     index = (std::size_t) - 1;

            std::size_t     next_event = (std::size_t) -1;
            std::size_t     previous_event = (std::size_t) -1;

            double          time = -1.0;
        };

        std::vector<Event> events;

        std::size_t         first_event;
        std::size_t         last_event;

        const std::size_t         NULL_EVENT;

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Resizes the event vector and initializes any new events with nullptr
        ///  @param     number_of_events tells the schedule how many events to plan for
        ///
        void resize_Event_List(const std::size_t);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Removes an Event from the linked list. Does not delete it
        ///  @param     event_id is the index of the event to extract
        ///
        void extract_Event_From_List(const Evolvix::Event_ID);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Inserts an Event after the the specified Event
        ///  @param     event_to_insert is the event to insert
        ///  @param     after_event is the Event to insert the event_to_insert after
        ///
        void insert_After_Event(const Evolvix::Event_ID, const Evolvix::Event_ID);

        ////////////////////////////////////////////////////////////////////////////////
        ///  @details   Inserts an Event before the the specified Event
        ///  @param     event_to_insert is the event to insert
        ///  @param     before_event is the Event to insert the event_to_insert before
        ///
        void insert_Before_Event(const Evolvix::Event_ID, const Evolvix::Event_ID);
    };
}}}

#endif
