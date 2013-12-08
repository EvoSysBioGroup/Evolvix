# TimeSeries in Evolvix (2013-09-09) #


By default, Evolvix will output:

* An overview TimeSeries for containing the time course of each Part
* An individual TimeSeries for each Part

However, the user has the ability to define any additional TimeSeries they wish to see. This is done by declaring a **TimeSeries**. The most basic TimeSeries is declared as follows:
<pre>
**TimeSeries** My_Time_Series {
	Record Separately the Amount of Part My_Part
}
</pre>
The shown code declares a TimeSeries named My_Time_Series that plots the time course of the Part named My_Part. The features of this TimeSeries (limits, frequency of points, etc.) are automatically set to default values; the only required input from the user is which Part(s) to be plotted. However, a fully fleshed out TimeSeries could look like:
<pre>
**TimeSeries** My_Time_Series {
	Record Separately the Amount of Part My_Part, My_Part_2
	From	0
	Until 1000
	Ignore values below 10
	Ignore values above 100
	Report whenever values change by 2 [ % Relative Difference  ]
	Report whenever times change by 1 [ min ]
	Report times when crossing values 4, 5, 6
	Report values when crossing times 10, 20, 50
}
</pre>

If additional lines other than the 'Record Separately' line are included, they must be included in the order they are listed in the sample TimeSeries above. Let's elaborate on these additional lines.

## Record Separately the Amount of Part ##

This is the only required line (other than the declaration) for a user-defined TimeSeries. This line lists the Part(s) to be plotted in the TimeSeries. Additional Parts are separated by commas. If we wanted to plot one Part, we would use:
<pre>
**Record Separately the Amount of Part** My_Part
</pre>
If we wanted to plot three Parts, we would use:
<pre>
**Record Separately the Amount of Part** My_Part, My_Part_2, My_Part_3
</pre>

## From & Until ##

These lines declare the endpoints of the TimeSeries. `From` is the time point at which the TimeSeries begins and `Until` is the time point at which the Time Series ends. 

By default, a TimeSeries will run `From 0` to `Until` the defined Simulation end time.

For example, if we defined a Simulation as follows:
<pre>
Simulate deterministically until time = 100
</pre>
This TimeSeries would by default run `From 0 Until 100`.

If we were to declare our own endpoints of a TimeSeries as follows:
<pre>
**From** 5
**Until** 12
</pre>
This syntax would plot a time course from 5 to 12. The only requirement for declaring the endpoints is that the From value must be smaller than the Until value. For example, a TimeSeries can not be From 8 Until 4. 

## Ignore Values Below & Ignore Values Above ##

These lines tell the TimeSeries to only plot the values within their range. For example, if we declared a range as follows:
<pre>
**Ignore values below** 5
**Ignore values above** 20
</pre>
This would tell the TimeSeries to only plot points at which the Part Amount was between 5 and 20. The user does not need to include both of these lines in their TimeSeries definition. However, if they choose to include both, the upper limit must be larger than the lower limit. For example, you can not `Ignore values below 10` and `Ignore values above 8`.

**WARNING**: If the TimeSeries is plotting the results of a deterministic simulation, limits greater than or equal to 1000 will produce an error. This will be fixed in a subsequent update to Evolvix. 

If this plotting range is not declared, the default range is -1e100 to 1e100.

## Report whenever values change by ##

This line allows the user to choose a threshold for when data will be included in the TimeSeries. By setting this threshold, the user defines when a data point will be plotted. 

There are three types of thresholds the user can define:

* **% Relative Difference**: a new point is plotted when it differs from the previous point by the defined percent
* **Absolute**: a new point is plotted when it differs from the previous point by the defined Amount
* **Magnitudinal**: a new point is plotted when it differs from the previous point by the defined decadic logarithmic difference

Only one 'Report whenever values change' line can be used in a TimeSeries. 

If wanted our TimeSeries to plot a point only when the new value differed from the old value by more than 2% we would use the following syntax:
<pre>
**Report whenever values change by** 0.02 [% Relative Difference]
</pre>

If we wanted our TimeSeries to plot a point only when the new value differed from the old value by more than an Amount of 5, we would use the following syntax:
<pre>
**Report whenever values change by** 5 [Absolute]
</pre>

If we wanted our TimeSeries to plot a point only when the new value differed from the old value by a factor of 10 (decadic log of the new value is 1 larger than the decadic log of the old value), we would use the following syntax:
<pre>
**Report whenever values change by** 1 [Magnitudinal]
</pre>

If one of these values is not included, the default is `0.05 [Magnitudinal]`.

##Report whenever times change by

This line tells the TimeSeries to plot points at a defined fixed interval. If we wanted to plot a point every 1 minute, we would use the following syntax:
<pre>
**Report whenever times change by** 1 [ min ]
</pre>
A unit must be put in the brackets, but anything can be put there. There is no default setting for this function; it will only be included when the user defines it. 
## Report times when crossing values ##
This line tells the TimeSeries to plot points whenever the Amount of the Part(s) is exactly the defined value(s). When defining more than one value, these values must be separated by commas.

For example, if we wish to plot points when the Amount of our Part is exactly 10, 20, 30, and 40, we would use the following syntax:
<pre>
**Report times when crossing values** 10, 20, 30, 40
</pre>
There is no default setting for this function; it will only be included when the user defines it. 

## Report values when crossing times ##

This line tells the TimeSeries to plot points at exactly the times defined. When defining more than one time, the times must be separated by commas.

For example, if we wish to plot points at times 1, 2, 3, 4, we would use the following syntax:
<pre>
**Report values when crossing times** 1, 2, 3, 4
</pre>

The times included in this line must be within the range of the simulation. For example, if the simulation was run until time = 100, then the times in the line must be between 0 and 100. 	