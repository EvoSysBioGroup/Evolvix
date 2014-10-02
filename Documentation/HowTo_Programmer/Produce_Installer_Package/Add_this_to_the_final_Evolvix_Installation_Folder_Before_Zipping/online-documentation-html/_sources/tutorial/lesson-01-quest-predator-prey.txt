****************************************************************************************** 
Tutorial Start Modeling with Evolvix: A very simple model of predator-prey mass action
****************************************************************************************** 

by Jacob Goldfinger 

Here we will cover:

- A very brief introduction to Evolvix and mathematical modeling
- How to convert a simple biological model into Evolvix code
- How to use Evolvix to obtain information about this system
 
 
Quests, question and mathematical models
------------------------------------------------------------------------------------------

A Quest is a pursuit made in order to obtain something. Creating an
Evolvix Quest allows us to obtain information about the model of a biological system
by simulating it with the goal to answer a question.

A mathematical model describes a system in a particular mathematical
form that builds on well-defined assumptions and facilitates the computation of
various properties of interest. There are various mathematical forms
that are frequently used for building models of biological (and other) systems.
Some of them are easier to compose than others. 

Evolvix provides a form that makes it relatively simple to describe a broad range of models.
Once described in Evolvix, a particular model can be converted automatically into 
various mathematical forms that facilitate particular 
specific analyses or simulation techniques.

It is important when building and analyzing mathematical models
to keep in mind the question that motivated the construction of the model, 
otherwise we risk creating a model that answers a question that nobody asked. 
Our question is what we seek to know about a system and if we build a good model,
this question will profoundly affect what we include into our model and what we abstract away 
or ignore. Because of this importance, Evolvix provides 
a way to make such motivating questions first-class citizens in the Evolvix code that
describes models and simulation tasks.

In this first lesson we will use a very simple biological model that 
consists of Snowshoe Hares (the prey) and Canada Lynx (the predators).
We will create an Evolvix Quest to answer the Question of
how many hares and lynx can we expect in five years if we start with specific
population counts and defined rates of birth and death.

The steps we will follow to create our Quest will be:

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

Let's make a Quest!

1. Define the Quest and Question
------------------------------------------------------------------------------------------

The first step is to define our Question. This Question motivates our Quest for answers,
which we will obtain in the form of simulation results after a defined simulation Tasks 
have been completed. 

In this example, we want to know how many hares and lynx there will be 
after five years if we start with 27000 hares and 8500 lynx.

Let's begin by defining an **Evolvix Quest** and
documenting our **Question**:: 


    Evolvix Quest ( 
    
	    Question: "How many hares and lynx will there be in five years?"
	      
        """
        Details: 
        We assume a starting point of 
         27000 Snowshoe Hares (have always enough to eat) and  
         8500 Canada Lynx (only eat Hares)
        in the study area, which we assume to be closed 
        (no migration in our out of that part of Canada). 
        We also assume that no other species interact with either and
        that the environment is constant enough and that
        our birth and death rates are correct and don't change over the 
        time horizon we are interested in. 
        """
    ) 


Here we have declared that our Quest is devoted to answering the question specified.
A one-line-summary of the Question is provided first (in single-double quotes) and
additional details are provided later (in triple-double quotes). Later we will 
learn that this structure is called an "InfoBlock" and that it 
can carry a great amount of details.

Now that we have begun our Quest by defining our Question, we are ready to
describe those aspects of our system that we think are important for answering our Question.





2. Define the Initial Amounts of the Parts
------------------------------------------------------------------------------------------

A model in Evolvix consists of Parts and Actions. 

   - **Parts** are the basic elements of a system. In our system there are two Parts: 
     Hares and Lynx. 
   - **Actions** are the events within the system that change the
     Amounts of our Parts. We will discuss Actions in the next section.

Our Question is about the Amount of Hares and Lynx that 
will be there in five years. To compute this, we  need to define somewhere in our Quest
how many Hares and Lynx there are now. 

In Evolvix we can do this with an "**Initial Amount**" phrase. It gives

   - the Name of a Part and
   - an Amount, which is assigned to the named Part at the start of a simulation.

The Name of a Part is an Identifier that unambiguously identifies a given Part
in an Evolvix Model.  Formally, in Evolvix we write:

.. parsed-literal::
   Initial Amount of *PartName* = *AmountNumber*  
 
where the *PartName* and *AmountNumber* are substituted appropriately. Let's define
the Initial Amount for the Parts in our Quest, which is the number of
Hares and Lynx there are right now (year 0):

.. parsed-literal::
	**Initial Amount** of Hares = 27000
	**Initial Amount** of Lynx  =  8500
	
To state the obvious, these lines describe a system that consists of 27000 Hares
and 8500 Lynx initially. 

Please note that Hares and Lynx are
capitalized. Evolvix is case-sensitive: if we capitalize a Part name
anywhere, we must capitalize it always.

Now that we've defined the Initial Amounts, we can move on to describe
the events that change these Amounts: the Actions. 



3. Define the Actions
------------------------------------------------------------------------------------------

The Amounts of Hares and Lynx present in the system are constantly
changing. In Evolvix, we use **Actions** to represent these changes.
Every Action has a Rate that describes how often these changes occur (more often =
higher Rate = higher Frequency = lower waiting time between events).  Our
system consists of four Actions and we will cover each of them in detail.

To define an Action we need to specify:

- The consumed Part(s)  ("Input")
- The produced Part(s)  ("Output")
- The Rate at which the Action occurs

All of this is very similar to a the concept of chemical reactions, where:


.. parsed-literal::
   Input_Molecule_A  + B    ----[react to produce]----->   Output_Molecule_C

Indeed, Evolvix is using a syntax that mimics this way of writing chemical reactions.
The reaction above would be written as the following Action in Evolvix:

.. parsed-literal::
	**Action**  ( Input_Molecule_A  + B  ------>   Output_Molecule_C )

Note that neither of the Actions above had specified a Rate. In Evolvix this would mean that
we can automatically assume a standard rate of 1. 

If we are working in a big system and want to make it easy to specify which Action
we are discussing, then we can also specify a:

- ``UserName`` like for example: ``MyFirst_Action`` and a
- ``UserIndex`` which can just number all actions in the model in a sequence.

This translates into the following syntax example, where we made the standard rate explicit:

.. parsed-literal::
	Action UserIndex UserName ( 
	
	        Input_Consumed_1 + Input_Consumed_2 
	        ----------[ Rate = 1 ]------------> 
	        Output_Produced 
	        
	)
	
If you add a consumed Part *and* a produced part, then the Part Amount is
not changed, but it affects the overall rate of this Action. This can be used
to model what catalysts do for an Action and can also be used to give 
parameters a name. Setting such named parameters to an Amount of 0 will switch
off an Action, setting them to an Amount of 1, will make the effects of the 
parameter disappear.  

Now back to Hares and Lynx. Before we code our Actions, it is important to 
think about the Question we are asking and the assumptions we make.
We listed the most important assumptions as part of the details of the Question we 
specified when defining our Quest. 

These assumptions mean that our system consists
solely of Snowshoe Hares and Canada Lynx. While other animals are certainly 
present in the real system, we assume that their presence has no effect 
on the Hares-Lynx system and can thus be ignored in our model.
Another assumption we make is an unlimited supply of food for Hares, so we do not 
need to model vegetation either. 

These assumptions lead us to create four Actions for our Quest which
implements what is known as the "Lotka-Volterra model of predator-prey dynamics" 
(see "Supplementary Info" at the end of this lesson).


In qualitative terms, these Actions are:

1.	The Hares population increases due to the Hares breeding
2.  The Hares population decreases due to Lynx eating Hares
3.  The Lynx population increases due to Lynx breeding (to do so, they must consume enough Hares)
4.  The Lynx population decreases due to some Lynx dying of starvation

Let's convert these qualitative descriptions into valid Evolvix Actions by
using the Action blueprint presented above. Details on how we obtained the
the following rates are discussed at the end of this lesson.

**Action 1**: The Hares population increases due to the Hares breeding

.. parsed-literal::
	 **Action** 1 Hares_Breeding ( 1 Hares ---[ Rate = 1.5 ]---> 2 Hares )

This Action states that on average Hares reproduce into two Hares at an 
effective rate of 1.5 times per year.

**Action 2**: The Hares population decreases due to Lynx killing Hares

.. parsed-literal::
	**Action** 2 Lynx_Eating ( 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx )

This Action states that on average at a rate of 0.000225 times a year,
one of the Lynx kills one of the Hares.

**Action 3**: The Lynx population increases due to Lynx eating Hares

.. parsed-literal::
	**Action** Lynx_Breeding ( 1 Lynx + 1 Hares ---[ Rate = 0.000045 ]---> 2 Lynx )

This Action states that on average at a rate of 0.000045 times a year,
one of the Lynx consumes one of the Hares to produces an additional
Lynx. This may be confusing; note that this Action is very similar to
Action 2. This will also be addressed in the supplement. 

**Action 4**: The Lynx population decreases due to some Lynx dying from starvation

.. parsed-literal::
	**Action** Lynx_Dying ( 1 Lynx ---[ Rate = 0.225]---> 0 Lynx )

This Action states that on average at a rate of 0.225 times year, a Lynx
will die from starvation. 

Now that we have defined all of our Actions, we only have one step
remaining: to define our simulation!

4. Define the Simulation
------------------------------------------------------------------------------------------

The purpose of a Quest is to answer a Question about a biological
system. We asked the Question in step one. We converted our system into
a series of Parts and Actions in steps two and three. To complete our
Quest, we will **Simulate** our system in a manner that is sufficient to
answer our Question.

There are two broad classes of simulations in Evolvix: deterministic and
stochastic. Stochastic simulations include randomness while
deterministic simulations do not. This means that every time we run the
same deterministic simulation of the same system, we will get the same
results. For this tutorial, we will use a deterministic simulation.

Our Question asked: "How many Lynx and Hares will there be in five
years?". We will Simulate our system deterministically for five years to
answer this Question:

.. parsed-literal::
	**Simulate** deterministically until 5 
	
That's it! The Simulation we have defined is sufficient to answer
our Question. We have now specified the source code for our Quest
and when we run it in Evolvix, it will by default produce a plot that
allows us to read off the Amounts for a given time.

We have now completed our first very simple Quest! 
We have covered enough ground to have a starting point for 
exploring the many possibilities 
of how to analyze models using Evolvix.

Summary
------------------------------------------------------------------------------------------

We began this lesson with a discussion of Evolvix and mathematical
modeling. We then discussed Quests and the procedure to construct one.
The four steps to create a Quest are:

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

Step one asks what we want to know about our biological system. Steps
two and three convert that system into a usable format. Step four
simulates the system to get us the information we want to know.

Let's look at the complete **Quest**::
 
 	Evolvix Quest ( Question: "How many hares and lynx will there be in five years?" )
	
	Initial Amount of Hares = 27000
	Initial Amount of Lynx = 8500
	
	**Action** Hares_Breeding ( 1 Hares          ---[ Rate = 1.5      ]---> 2 Hares)
	**Action** Lynx_Eating    ( 1 Hares + 1 Lynx ---[ Rate = 0.000225 ]---> 1 Lynx )
	**Action** Lynx_Breeding  ( 1 Hares + 1 Lynx ---[ Rate = 0.000045 ]---> 2 Lynx )
	**Action** Lynx_Dying     (           1 Lynx ---[ Rate = 0.225    ]---> 0 Lynx )
	
	Simulate deterministically until 5


Supplementary Info
------------------------------------------------------------------------------------------

We used the Lotka-Volterra equations for predator-prey dynamics to create the Actions in this lesson. 

.. math::
	\frac{dHares}{dt} = (1.5 * Hares) - (0.000225 * Hares * Lynx)
	

	\frac{dLynx}{dt} = (0.000045 * Hares * Lynx) - (0.225 * Lynx)



Because the Lotka-Volterra model is so old, we were unable to find a
specific paper that describes the interaction between the Snowshoe Hare
and the Canada Lynx using that model. We were, however, able to find
long-term data that suggest that both Hare [1]_ and Lynx [2]_ populations
fluctuate in an 8-11 year cycle. It has also been verified that the Lynx
population cycle follows the Hare population cycle [3]_. We created our own
parameters for the Lotka-Volterra equations that created oscillations
similar to these 8-11 year experimentally-proven oscillations, using the
same population data that these papers used.

The four Actions in the paper are based off the four terms of the two
Lotka-Volterra equations.

The first term in the first equation, *1.5 * Hares* , corresponds with
the first Action: HaresBreeding. On average over the entire Hare
population, each Hare produces another Hare at a rate of 1.5.

You may have been confused by the similarity between the second and
third Actions; LynxEating and LynxBreeding, which correspond to the
second term of the first equation, *-0.000225 * Hares * Lynx* , and the
first term of the second equation *0.000045 * Hares * Lynx* ,
respectively. Whenever a Hare and a Lynx meet, the Lynx kills the Hare.
Both of these Actions describe this interaction. However, Lynx eat
Hares to use them as a energy source. Once they have consumed enough
Hares, they will have gathered enough energy to reproduce. The Action
HaresKilled states that a Lynx kills a Hare, but *does not* produce a
Lynx from this kill, at a rate of 0.000225. The Action LynxBreeding
states that a Lynx kills a hare, and *does* produce another Lynx from
this kill, at a rate of 0.000045. To simplify this explanation, look at
the ratio of the rates. 0.000225:0.000045 is the same as the ratio 5:1.
You can think of these two Actions together as: it takes six Hares for a
Lynx to gather enough energy to reproduce.

The second term of the second equation  *0.225 * Lynx* corresponds with
the fourth Action: LynxDying. When a Lynx fails to consume any Hares, it
will die. On average over the entire Lynx population, a Lynx dies at a
rate of 0.225.

.. [1] MacLulich DA (1957) The place of change in population processes. Journal of Wildlife Management 21: 293-299.'

.. [2] Elton C, Nicholson M (1942) The ten-year cycle in the numbers of the lynx in Canada. Journal of Animal Ecology 11: 215-244.

.. [3] Tyson R, Haines S, Hodges KE (2010) Modelling the Canada lynx and snowshoe hare population cycle: the role of specialist predators. Theoretical Ecology 3: 97-111. 