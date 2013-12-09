****************************************************************************************** 
Lesson 2: Michaelis-Menten using Mass Action
****************************************************************************************** 

In this second lesson, we will cover:

- A review of how to construct a Quest

In lesson one, we learned how to make Quest in Evolvix. The Quest we
made modeled a very simple, fictional predator-prey system. The systems
you are interested in will likely be much more complicated.

The Actions in the predator-prey example follow the Law of Mass Action.
This means that their rates are directly proportional to the
concentrations of the reactants alone. Let's look at an example from
lesson one:

.. parsed-literal::
	**Action** HaresBreeding { 1 Hares ---[ Rate = 1.5 ]---> 2 Hares }

The rate of this Action is based solely on the rate constant (1.5) and
the amount (population size) of Hares in the system. No other aspect of the
predator-prey system factors into this Action's rate.

Humans metabolize ethanol through a series of enzyme-catalyzed
reactions. In this second lesson, we will use Evolvix to model the first
two steps of this metabolism: the oxidation of ethanol to acetaldehyde
and the oxidation of acetaldehyde to acetic acid. The enzymes that
catalyze these two reactions are alcohol dehydrogenase and aldehyde
dehydrogenase respectively. Both of these enzymes have isozymes that
exist in the cytosol of liver cells. 

We will create a Quest that models the metabolism from Ethanol to Acetic
Acid using Michaelis-Menten kinetics: one of the best-known models of
enzyme kinetics. If a substrate is converted into a product by an
enzyme, Michaelis-Menten kinetics breaks up this conversion into a
two-process sequence:

1. Substrate and enzyme binding to form a substrate-enzyme complex
2. The substrate-enzyme complex dissociating to produce the product and the enzyme

In this lesson, we will create a Quest with four Actions (two for each
oxidation). The steps to create this Quest are the same as the steps in
lesson 1:


1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

1. Define the Quest and Question
------------------------------------------------------------------------------------------

The first step is always to define our Quest and Question.
In this Quest, we will be interested in how long it takes the system to
metabolize all of the ethanol and acetaldehyde, leaving the system with
only acetic acid. Let's begin our Quest with the Question inside:

.. parsed-literal::
	**Evolvix Quest** {
		**Question:** "When will all of the Ethanol and Acetaldehyde be metabolized?"
	}

You probably noticed that this looks slightly different from our Quest
and Question in lesson one. Putting each piece of information on its own
line is good programming practice that will make your code much easier
to read. In the first lesson, our Quest was sufficiently simple that we
didn’t really need to do this. Most systems are much more complicated.
In this second lesson, we will put each piece of information on its own
line; you will see how this makes the code much easier to read.


2. Define the Initial Amounts of the Parts
------------------------------------------------------------------------------------------

This system has seven Parts:

- The three main molecules: Ethanol, Acetaldehyde, and Acetic_Acid
- The two enzymes: Alcohol_Dehydrogenase and Aldehyde_Dehydrogenase
- The two substrate-enzyme complexes: Complex_EtOH and Complex_MeCHO

The units of all of these parts are µmol. We initialize these like we
initialized our Hares and Lynx in lesson one:

.. parsed-literal::
	**Initial Amount** of Ethanol = 100000
	**Initial Amount** of Acetaldehyde = 1000
	**Initial Amount** of Acetic_Acid = 3000
	**Initial Amount** of Alcohol_Dehydrogenase = 10
	**Initial Amount** of Aldehyde_Dehydrogenase = 10
	**Initial Amount** of Complex_EtOH = 0
	**Initial Amount** of Complex_MeCHO = 0
	
Now that we have initialized our Parts we can move on to adding the Actions.
	
3. Define the Actions
------------------------------------------------------------------------------------------

The biological system we are converting to Evolvix has two oxidation
reactions which each consist of two steps. This gives us a total of four
Actions:

.. parsed-literal::
	**Action** Ox_1_Complex_Formation {
		Ethanol + Alcohol_Dehydrogenase ---[ Rate = 20 ]---> Complex_EtOH
	}
	**Action** Ox_1_Product_Formation {
		Complex_EtOH ---[ Rate = 53 ]---> Alcohol_Dehydrogenase + Acetaldehyde
	}
	**Action** Ox_2_Complex Formation {
		Acetaldehyde + Aldehyde_Dehydrogenase ---[ Rate = 170 ]---> Complex_MeCHO
	}
	**Action** Ox_2_Product_Formation {
		Complex_MeCHO ---[ Rate = 380 ]---> Acetic_Acid + Aldehyde_Dehydrogenase
	}

We have now coded all of our Actions! All we have left is to set up a
sufficient Simulation to answer our Question.

4. Define the Simulation
------------------------------------------------------------------------------------------

The final step in this Quest is to define the Simulation. Our Question
in Step One was "when will all of the ethanol and acetaldehyde be
metabolized?" We will want to run our simulation for long enough to
ensure that all of the ethanol and acetaldehyde will actually get used
up. Let's run the system for 1000 minutes: 

.. parsed-literal::
	**Simulate** stochastically until 1000
	
We have completed our second Quest!

Summary
------------------------------------------------------------------------------------------

In this second lesson we reviewed the steps in creating a Quest. These are:

1.	Define the Quest and Question
2.	Define the Initial Amounts of the Parts
3.	Define the Actions
4.	Define the Simulation 

Shown below is the complete Quest for this lesson with all four steps present:

.. parsed-literal::
	**Evolvix Quest** {
		**Question:** "When will all of the Ethanol and Acetaldehyde be metabolized?"
	}
	**Initial Amount** of Ethanol = 100000
	**Initial Amount** of Acetaldehyde = 1000
	**Initial Amount** of Acetic_Acid = 3000
	**Initial Amount** of Alcohol_Dehydrogenase = 10
	**Initial Amount** of Aldehyde_Dehydrogenase = 10
	**Initial Amount** of Complex_EtOH = 0
	**Initial Amount** of Complex_MeCHO = 0
	**Action** Ox_1_Complex_Formation {
		Ethanol + Alcohol_Dehydrogenase ---[ Rate = 20 ]---> Complex_EtOH
	}
	**Action** Ox_1_Product_Formation {
		Complex_EtOH ---[ Rate = 53 ]---> Alcohol_Dehydrogenase + Acetaldehyde
	}
	**Action** Ox_2_Complex Formation {
		Acetaldehyde + Aldehyde_Dehydrogenase ---[ Rate = 170 ]---> Complex_MeCHO
	}
	**Action** Ox_2_Product_Formation {
		Complex_MeCHO ---[ Rate = 380 ]---> Acetic_Acid + Aldehyde_Dehydrogenase
	}
	**Simulate** stochastically until 1000



Supplementary Info
------------------------------------------------------------------------------------------

The Michaelis-Menten equation for reaction rate with an enzyme is a
commonly used model for enzyme kinetics. This equation has been defined
as [1]_

.. math::
	Rate = \frac{ [Enzyme] * kcat * [Substrate] }{ Km + [Substrate]}

Using the Michaelis-Menten equation requires two
experimentally-determined constants; kcat and Km, for each enzyme. 

**Alcohol Dehydrogenase** [2]_

- Class-I γγ isozyme in liver cell cytosol at a pH of 7.5
- Km listed as 520 µM
- kcat listed as 53 /min

**Aldehyde Dehydrogenase** [3]_

- ALDH-1 isozyme in liver cell cytosol at a pH of 7.5
- Km listed as 180 µM
- kcat listed as 380 /min



.. [1] Cornish-Bowden, A. "Introduction to Enzyme Kinetics." *Fundamentals of Enzyme Kinetics.* Wiley-Blackwell: 2012. Page 33. Print. 
.. [2] Svensson S, Some M, Lunsjo A, Helander A, Cronholm T, Hoog J (1999) Activities of human alcohol dehydrogenases in the metabolic pathways of ethanol and serotonin. European Journal of Biochemistry 262: 324-329.
.. [3] Klyosov AA, Rashkovetsky LG, Tahir MK, Keung WM (1996) Possible role of liver cytosolic and mitochondrial dehydrogenases in acetaldehyde metabolism. Biochemistry 35: 4445-4456. 