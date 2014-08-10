/// 
///  @file  Schedule.cpp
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

#include <Evolvix_Headers/Model_Analyzer/SSA_NRM/Schedule.hpp>

namespace NRM = ::Evolvix::Model_Analyzer::NRM;
namespace E   = ::Evolvix;

NRM::Schedule::Schedule()
: NULL_EVENT((std::size_t) - 1)
{
    resize_Event_List(20);
}

NRM::Schedule::Schedule(const Evolvix::Event_ID event_id, const double time)
: NULL_EVENT((std::size_t) - 1)
{

    if (time < 0.0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not supported.");
    }
    if (event_id < 20) resize_Event_List(20);
    else resize_Event_List(event_id * 2);

    Add_Event(event_id, time);
}

NRM::Schedule::Schedule(const std::size_t number_of_events)
: NULL_EVENT((std::size_t) - 1)
{
    resize_Event_List(number_of_events);
}

NRM::Schedule::~Schedule() {}

void NRM::Schedule::Add_Event(const Evolvix::Event_ID event_id, const double time) {

    if (event_id + 1 > events.size()) resize_Event_List(events.size() + 10 * (event_id + 1 - events.size()));

    if (events[event_id] > 0.0) {
        throw E::Worker_Exception("An attempt to add an event with an event ID that already exists in the schedule class.");
    }
    if (time < 0.0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not currently supported.");
    }

    events[event_id] = time;
    schedule.emplace(time, event_id);

}

void NRM::Schedule::Update_Event(const Evolvix::Event_ID event_id, const double new_time) {

    if (event_id >= events.size()) {
        throw E::Worker_Exception("An attempt to update an event that doesn't yet exist in the schedule class.");
    }
    if (events[event_id] < 0.0) {
        throw E::Worker_Exception("An attempt to update an event that doesn't yet exist in the schedule class.");
    }
    if (new_time < 0.0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not supported.");
    }

    double previous_time = events[event_id];

    std::pair<std::multimap<double, Evolvix::Event_ID>::iterator, std::multimap<double, Evolvix::Event_ID>::iterator> events_at_time = schedule.equal_range(previous_time);
    std::multimap<double, Evolvix::Event_ID>::iterator current_event = events_at_time.first;

    while (current_event != events_at_time.second) {
        if ((*current_event).second == event_id) break;
    }

    events[event_id] = new_time;
    schedule.emplace_hint(current_event, new_time, event_id);

    schedule.erase(current_event);
}

void NRM::Schedule::Adjust_All_Events(const double time_shift) {

    if (time_shift == 0.0) return;

    else if (time_shift < 0.0) {
        std::multimap<double, Evolvix::Event_ID>::iterator current_event = schedule.begin();

        while (current_event != schedule.end()) {

            events[(*current_event).second] = (*current_event).first + time_shift;
            schedule.emplace_hint(current_event, (*current_event).first + time_shift, (*current_event).second);
            current_event = schedule.erase(current_event);
        }
    }

    else {
        std::multimap<double, Evolvix::Event_ID>::iterator current_event = schedule.end();

        while (current_event != schedule.begin()) {

            events[(*current_event).second] = (*current_event).first + time_shift;
            schedule.emplace_hint(current_event, (*current_event).first + time_shift, (*current_event).second);
            current_event = schedule.erase(current_event);
            current_event--;
        }
    }
}

void NRM::Schedule::Cancel_Event(const Evolvix::Event_ID event_to_cancel) {

    if (event_to_cancel >= events.size()) {
        throw E::Worker_Exception("An attempt to cancel an event that doesn't yet exist was made in the schedule class.");
    }
    if (events[event_to_cancel] < 0.0) {
        throw E::Worker_Exception("An attempt to cancel an event that doesn't yet exist in the schedule class.");
    }

    // Pull the event out of the schedule
    extract_Event_From_List(event_to_cancel);

    // And reset the Event in the list
    events[event_to_cancel] = -1.0;
}

void NRM::Schedule::Wipe() {

    events.clear();
    schedule.clear();
}

bool NRM::Schedule::Scheduled_Event(const Evolvix::Event_ID event_id) {

    if (event_id >= events.size()) {
        return false;
    }
    return ((events[event_id] < 0.0) ? false : true);
}

Evolvix::Event_ID NRM::Schedule::Next_Event() const {

    std::multimap<double, Evolvix::Event_ID>::const_iterator current_event = schedule.begin();

    return ( (current_event == schedule.end()) ? ((std::size_t) -1) : (*current_event).second );
}

double NRM::Schedule::Next_Event_Time() const {
    std::multimap<double, Evolvix::Event_ID>::const_iterator current_event = schedule.begin();

    return ((current_event == schedule.end()) ? -1 : (*current_event).first);
}

double NRM::Schedule::Event_Time(Evolvix::Event_ID event_id) const {

    if (event_id >= events.size()) {
        throw E::Worker_Exception("An attempt to query an event that doesn't yet exist was made in the schedule class.");
    }

    return events[event_id];
}

void NRM::Schedule::resize_Event_List(const std::size_t new_size) {

    events.resize(new_size);
}

void NRM::Schedule::extract_Event_From_List(const E::Event_ID event_to_extract) {

    if (event_to_extract >= events.size()) {
        throw E::Worker_Exception("An attempt to extract an event that doesn't yet exist was made in the schedule class.");
    }
    if (events[event_to_extract] < 0.0) {
        throw E::Worker_Exception("An attempt to extract an event that doesn't yet exist in the schedule class.");
    }

    // Pull it out of the schedule
    std::pair<std::multimap<double, Evolvix::Event_ID>::iterator, std::multimap<double, Evolvix::Event_ID>::iterator> events_at_time = schedule.equal_range(events[event_to_extract]);
    std::multimap<double, Evolvix::Event_ID>::iterator current_event = events_at_time.first;

    while (current_event != events_at_time.second) {
        if ((*current_event).second == event_to_extract) break;
    }

    schedule.erase(current_event);

}



