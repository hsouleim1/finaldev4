
```markdown
# Attendo

Attendo est une application web développée dans le cadre du cours 4WEB3 (HE2B - ESI).  
Son objectif est de faciliter la gestion des présences aux examens : création de sessions, attribution des locaux,
gestion des surveillants et enregistrement des étudiants présents ou absents.

## Fonctionnalités principales

- Authentification Google via Supabase Auth.
- Gestion des sessions d’examen : création, affichage et suppression.
- Gestion des locaux : assignation des étudiants et surveillants.
- Gestion des enseignants (table `teacher`) : sélection d’un surveillant pour chaque local.
- Prise de présence interactive : clic sur un étudiant pour le marquer présent/absent.
- Composants réutilisables :
  - `Table.vue` : affichage générique de données tabulaires.
  - `Breadcrumb.vue` : navigation hiérarchique basée sur les routes.

## Technologies utilisées

- Vue.js 3 (Composition API)  
- Vue Router (navigation)  
- Pinia (gestion d’état)  
- TailwindCSS (mise en page et styles)  
- Supabase (base de données Postgres + authentification Google)  
- ESLint (linting et bonnes pratiques)

## Structure du projet

```
```
attendo-g12345/
│── src/
│   ├── components/   # Composants réutilisables (Table, Breadcrumb, etc.)
│   ├── views/        # Pages principales (Sessions, UEs, Locaux, Présences…)
│   ├── service/      # Services pour accéder à Supabase (listSessionsService, etc.)
│   ├── router/       # Routes Vue Router
│   ├── store/        # Stores Pinia
│   └── App.vue       # Composant racine
│
│── public/           # Fichiers statiques
│── package.json      # Dépendances npm
│── tailwind.config.js
│── vite.config.js
└── README.md         # Documentation du projet
```
````

## Installation et exécution

### 1. Pré-requis
- Node.js (version 18+ recommandée)
- npm ou yarn
- Un compte Supabase configuré avec :
  - Base de données initialisée via les scripts SQL fournis
  - Table `teacher` et tables liées aux étudiants/UE
  - Authentification Google activée

### 2. Cloner le projet
```bash
git clone https://github.com/<ton-compte>/attendo-g12345.git
cd attendo-g12345
````

### 3. Installer les dépendances

```bash
npm install
```

### 4. Configurer l’environnement

Créer un fichier `.env` à la racine avec les variables fournies par Supabase :

```env
VITE_SUPABASE_URL=https://<your-project>.supabase.co
VITE_SUPABASE_KEY=your-anon-key
```

### 5. Lancer l’application

```bash
npm run dev
```

L’application est accessible sur `http://localhost:5173`.

## Développement

* Le code est structuré en vues (pages) et composants réutilisables.
* Les services centralisent l’accès aux données Supabase.
* La gestion d’état global est assurée par Pinia (sessions, utilisateur connecté, etc.).

## Auteurs

Projet développé par Hodo Souleiman Ahmed dans le cadre du cours 4WEB3 – Développement Web (HE2B – ESI).

## Notes

* Ce dépôt est pédagogique : il ne doit pas être utilisé en production sans renforcement de la sécurité et des contrôles d’accès.
* Les données d’authentification Supabase (URL, clé) ne doivent pas être exposées publiquement.

```
